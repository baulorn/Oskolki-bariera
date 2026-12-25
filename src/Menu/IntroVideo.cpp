
#include "IntroVideo.h"

extern "C"
{
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
    #include <libavutil/imgutils.h>
    #include <libavutil/channel_layout.h>
    #include <libavutil/samplefmt.h>
    #include <libswscale/swscale.h>
    #include <libswresample/swresample.h>
}

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>
#include <memory>

#include <SFML/Audio.hpp>

class IntroVideo::Impl
{
public:
    struct VideoFrame
    {
        double timestamp = 0.0;
        std::vector<std::uint8_t> pixels;
    };

    std::vector<VideoFrame> frames;

    sf::Texture texture;
    std::unique_ptr<sf::Sprite> sprite;

    sf::SoundBuffer soundBuffer;
    std::unique_ptr<sf::Sound> sound;

    double duration = 0.0;
    double elapsed = 0.0;

    std::size_t currentFrame = 0;

    bool isLoaded = false;
    bool isFinished = false;

    unsigned int width = 0;
    unsigned int height = 0;

    bool decode(const std::string& filePath)
    {
        AVFormatContext* format = nullptr;

        if (avformat_open_input(&format, filePath.c_str(), nullptr, nullptr) < 0)
        {
            std::cerr << "IntroVideo: cannot open video file.\n";
            return false;
        }

        if (avformat_find_stream_info(format, nullptr) < 0)
        {
            std::cerr << "IntroVideo: cannot read stream information.\n";
            avformat_close_input(&format);
            return false;
        }

        const int videoIndex =
            av_find_best_stream(format, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);

        const int audioIndex =
            av_find_best_stream(format, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);

        if (videoIndex < 0)
        {
            std::cerr << "IntroVideo: video stream not found.\n";
            avformat_close_input(&format);
            return false;
        }

        AVStream* videoStream = format->streams[videoIndex];

        const AVCodec* videoDecoder =
            avcodec_find_decoder(videoStream->codecpar->codec_id);

        if (!videoDecoder)
        {
            avformat_close_input(&format);
            return false;
        }

        AVCodecContext* videoContext =
            avcodec_alloc_context3(videoDecoder);

        if (!videoContext)
        {
            avformat_close_input(&format);
            return false;
        }

        if (avcodec_parameters_to_context(
                videoContext, videoStream->codecpar) < 0 ||
            avcodec_open2(videoContext, videoDecoder, nullptr) < 0)
        {
            avcodec_free_context(&videoContext);
            avformat_close_input(&format);
            return false;
        }

        width = static_cast<unsigned int>(videoContext->width);
        height = static_cast<unsigned int>(videoContext->height);

        SwsContext* scaler = nullptr;
        AVFrame* frame = av_frame_alloc();
        AVPacket* packet = av_packet_alloc();

        if (!frame || !packet)
        {
            av_frame_free(&frame);
            av_packet_free(&packet);
            avcodec_free_context(&videoContext);
            avformat_close_input(&format);
            return false;
        }

        auto receiveVideoFrames = [&]()
        {
            while (avcodec_receive_frame(videoContext, frame) >= 0)
            {
                VideoFrame result;

                if (frame->best_effort_timestamp != AV_NOPTS_VALUE)
                {
                    result.timestamp =
                        frame->best_effort_timestamp *
                        av_q2d(videoStream->time_base);
                }
                else
                {
                    result.timestamp =
                        static_cast<double>(frames.size()) / 24.0;
                }

                result.pixels.resize(
                    static_cast<std::size_t>(width) * height * 4);

                scaler = sws_getCachedContext(
                    scaler,
                    videoContext->width,
                    videoContext->height,
                    videoContext->pix_fmt,
                    videoContext->width,
                    videoContext->height,
                    AV_PIX_FMT_RGBA,
                    SWS_BILINEAR,
                    nullptr,
                    nullptr,
                    nullptr
                );

                if (scaler)
                {
                    std::uint8_t* destination[] =
                    {
                        result.pixels.data()
                    };

                    int lines[] =
                    {
                        static_cast<int>(width * 4)
                    };

                    sws_scale(
                        scaler,
                        frame->data,
                        frame->linesize,
                        0,
                        videoContext->height,
                        destination,
                        lines
                    );

                    frames.push_back(std::move(result));
                }

                av_frame_unref(frame);
            }
        };

        AVCodecContext* audioContext = nullptr;
        SwrContext* resampler = nullptr;

        std::vector<std::int16_t> audioSamples;

        constexpr int outputSampleRate = 44100;
        constexpr int outputChannels = 2;

        if (audioIndex >= 0)
        {
            AVStream* audioStream = format->streams[audioIndex];

            const AVCodec* audioDecoder =
                avcodec_find_decoder(audioStream->codecpar->codec_id);

            if (audioDecoder)
            {
                audioContext = avcodec_alloc_context3(audioDecoder);

                if (audioContext &&
                    avcodec_parameters_to_context(
                        audioContext, audioStream->codecpar) >= 0 &&
                    avcodec_open2(audioContext, audioDecoder, nullptr) >= 0)
                {
                    AVChannelLayout outputLayout =
                        AV_CHANNEL_LAYOUT_STEREO;

                    if (swr_alloc_set_opts2(
                            &resampler,
                            &outputLayout,
                            AV_SAMPLE_FMT_S16,
                            outputSampleRate,
                            &audioContext->ch_layout,
                            audioContext->sample_fmt,
                            audioContext->sample_rate,
                            0,
                            nullptr) < 0 ||
                        !resampler ||
                        swr_init(resampler) < 0)
                    {
                        swr_free(&resampler);
                    }

                    av_channel_layout_uninit(&outputLayout);
                }
                else
                {
                    avcodec_free_context(&audioContext);
                }
            }
        }

        auto receiveAudioFrames = [&]()
        {
            if (!audioContext || !resampler)
                return;

            AVFrame* audioFrame = av_frame_alloc();

            if (!audioFrame)
                return;

            while (avcodec_receive_frame(audioContext, audioFrame) >= 0)
            {
                const int outputCapacity = static_cast<int>(
                    av_rescale_rnd(
                        swr_get_delay(resampler, audioContext->sample_rate) +
                            audioFrame->nb_samples,
                        outputSampleRate,
                        audioContext->sample_rate,
                        AV_ROUND_UP
                    )
                );

                std::vector<std::int16_t> converted(
                    static_cast<std::size_t>(
                        outputCapacity * outputChannels
                    )
                );

                std::uint8_t* output[] =
                {
                    reinterpret_cast<std::uint8_t*>(converted.data())
                };

                const int convertedSamples = swr_convert(
                    resampler,
                    output,
                    outputCapacity,
                    const_cast<const std::uint8_t**>(
                        audioFrame->extended_data
                    ),
                    audioFrame->nb_samples
                );

                if (convertedSamples > 0)
                {
                    converted.resize(
                        static_cast<std::size_t>(
                            convertedSamples * outputChannels
                        )
                    );

                    audioSamples.insert(
                        audioSamples.end(),
                        converted.begin(),
                        converted.end()
                    );
                }

                av_frame_unref(audioFrame);
            }

            av_frame_free(&audioFrame);
        };

        while (av_read_frame(format, packet) >= 0)
        {
            if (packet->stream_index == videoIndex)
            {
                if (avcodec_send_packet(videoContext, packet) >= 0)
                    receiveVideoFrames();
            }
            else if (audioContext &&
                     packet->stream_index == audioIndex)
            {
                if (avcodec_send_packet(audioContext, packet) >= 0)
                    receiveAudioFrames();
            }

            av_packet_unref(packet);
        }

        avcodec_send_packet(videoContext, nullptr);
        receiveVideoFrames();

        if (audioContext)
        {
            avcodec_send_packet(audioContext, nullptr);
            receiveAudioFrames();
        }

        sws_freeContext(scaler);
        swr_free(&resampler);

        av_frame_free(&frame);
        av_packet_free(&packet);

        avcodec_free_context(&videoContext);
        avcodec_free_context(&audioContext);

        avformat_close_input(&format);

        if (frames.empty())
        {
            std::cerr << "IntroVideo: no video frames decoded.\n";
            return false;
        }

        std::sort(
            frames.begin(),
            frames.end(),
            [](const VideoFrame& a, const VideoFrame& b)
            {
                return a.timestamp < b.timestamp;
            }
        );

        duration = frames.back().timestamp + 1.0 / 24.0;

        if (!audioSamples.empty())
        {
            // Усиливаем звук в два раза.
            // Ограничиваем значения, чтобы избежать переполнения.
            constexpr float audioGain = 2.0f;

            for (auto& sample : audioSamples)
            {
                const float amplified =
                    static_cast<float>(sample) * audioGain;

                sample = static_cast<std::int16_t>(
                    std::clamp(
                        amplified,
                        -32768.0f,
                        32767.0f
                    )
                );
            }

            const std::vector<sf::SoundChannel> channelLayout =
            {
                sf::SoundChannel::FrontLeft,
                sf::SoundChannel::FrontRight
            };

            if (soundBuffer.loadFromSamples(
                    audioSamples.data(),
                    audioSamples.size(),
                    outputChannels,
                    outputSampleRate,
                    channelLayout))
            {
                sound = std::make_unique<sf::Sound>(soundBuffer);

                sound->setVolume(100.0f);

                duration = std::max(
                    duration,
                    static_cast<double>(audioSamples.size()) /
                        (outputSampleRate * outputChannels)
                );
            }
        }

        if (!texture.resize({width, height}))
        {
            std::cerr << "IntroVideo: cannot create texture.\n";
            return false;
        }

        texture.update(frames.front().pixels.data());
        sprite = std::make_unique<sf::Sprite>(texture);

        isLoaded = true;

        std::cout << "IntroVideo: loaded "
                  << frames.size() << " frames.\n";

        return true;
    }

    void updateFrame()
    {
        if (frames.empty())
            return;

        while (currentFrame + 1 < frames.size() &&
               frames[currentFrame + 1].timestamp <= elapsed)
        {
            ++currentFrame;
        }

        texture.update(frames[currentFrame].pixels.data());
    }
};

IntroVideo::IntroVideo()
    : m_impl(std::make_unique<Impl>())
{
}

IntroVideo::~IntroVideo() = default;

bool IntroVideo::load(const std::string& filePath)
{
    return m_impl->decode(filePath);
}

void IntroVideo::start()
{
    if (!m_impl->isLoaded)
        return;

    m_impl->elapsed = 0.0;
    m_impl->currentFrame = 0;
    m_impl->isFinished = false;

    if (m_impl->sound)
        m_impl->sound->play();

    m_impl->updateFrame();
}

void IntroVideo::update(float deltaTime)
{
    if (!m_impl->isLoaded || m_impl->isFinished)
        return;

    m_impl->elapsed += deltaTime;

    m_impl->updateFrame();

    if (m_impl->elapsed >= m_impl->duration)
    {
        m_impl->isFinished = true;

        if (m_impl->sound)
            m_impl->sound->stop();
    }
}

void IntroVideo::draw(sf::RenderWindow& window)
{
    if (!m_impl->isLoaded || !m_impl->sprite)
        return;

    // Получаем активное представление игры.
    const sf::View& view = window.getView();

    const sf::Vector2f viewSize = view.getSize();
    const sf::Vector2f viewCenter = view.getCenter();

    if (viewSize.x <= 0.0f || viewSize.y <= 0.0f)
        return;

    // Масштабируем видео так, чтобы оно полностью заполняло экран.
    // Пропорции исходного изображения сохраняются.
    const float scaleX = viewSize.x / static_cast<float>(m_impl->width);
    const float scaleY = viewSize.y / static_cast<float>(m_impl->height);

    const float scale = std::max(scaleX, scaleY);

    const float displayedWidth =
        static_cast<float>(m_impl->width) * scale;

    const float displayedHeight =
        static_cast<float>(m_impl->height) * scale;

    m_impl->sprite->setScale({scale, scale});

    // Центрируем изображение относительно игрового представления.
    m_impl->sprite->setPosition({
        viewCenter.x - displayedWidth / 2.0f,
        viewCenter.y - displayedHeight / 2.0f
    });

    window.draw(*m_impl->sprite);
}

void IntroVideo::skip()
{
    if (m_impl->sound)
        m_impl->sound->stop();

    m_impl->isFinished = true;
}

bool IntroVideo::finished() const
{
    return m_impl->isFinished;
}

bool IntroVideo::loaded() const
{
    return m_impl->isLoaded;
}
