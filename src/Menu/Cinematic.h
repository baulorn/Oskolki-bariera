
#pragma once

// Cinematic.h
// Вступительный синематик «Осколков барьера».
// SFML 3.1.0 / C++17.

#include "Menu/UICommon.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

class Cinematic
{
public:
    struct Frame
    {
        const char* imagePath;
        float duration;
        float fadeIn;
        float fadeOut;
        const wchar_t* subtitle;
    };

    explicit Cinematic(const sf::Font& font)
        : m_skipHint(
            font,
            wide(L"Пробел — далее    Esc — пропустить"),
            20
        )
        , m_subtitle(font, wide(L""), 26)
    {
        m_frames =
        {
            {
                "Oskolki/Cinematic/frame_01.png",
                8.f, 1.2f, 1.2f,
                L"Мир стоял тысячу лет — и барьер держал."
            },
            {
                "Oskolki/Cinematic/frame_02.png",
                8.f, 1.2f, 1.2f,
                L"Пока держал."
            },
            {
                "Oskolki/Cinematic/frame_03.png",
                8.f, 1.2f, 1.2f,
                L"В ту ночь небо над цитаделью треснуло первым."
            },
            {
                "Oskolki/Cinematic/frame_04.png",
                8.f, 1.2f, 1.2f,
                L"Свет купола слабел, но никто не хотел замечать трещин."
            },
            {
                "Oskolki/Cinematic/frame_05.png",
                8.f, 1.2f, 1.2f,
                L"Илара услышала зов, которого не должно было быть."
            },
            {
                "Oskolki/Cinematic/frame_06.png",
                8.f, 1.2f, 1.2f,
                L"Из-за границы пришёл чужак, несущий следы серой чумы."
            },
            {
                "Oskolki/Cinematic/frame_07.png",
                8.f, 1.2f, 1.2f,
                L"Таллис верил, что ещё сможет удержать свет."
            },
            {
                "Oskolki/Cinematic/frame_08.png",
                8.f, 1.2f, 1.2f,
                L"Но древняя печать уже пробуждалась под руинами."
            },
            {
                "Oskolki/Cinematic/frame_09.png",
                8.f, 1.2f, 1.2f,
                L"За ней ждала Та, что спала в Бездне."
            },
            {
                "Oskolki/Cinematic/frame_10.png",
                8.f, 1.2f, 1.2f,
                L"И судьба Асталии оказалась в руках тех, кто осмелился сделать выбор."
            }
        };

        m_skipHint.setFillColor(sf::Color(180, 180, 190));

        m_subtitle.setFillColor(sf::Color(230, 225, 200));
        m_subtitle.setOutlineColor(sf::Color(0, 0, 0, 180));
        m_subtitle.setOutlineThickness(1.f);
    }

    // --------------------------------------------------
    // Загрузка всех кадров
    // --------------------------------------------------

    bool loadAssets()
    {
        m_loaded.clear();
        m_hasLoadedFrames = false;
        m_index = m_frames.size();
        m_t = 0.f;

        std::vector<sf::Texture> loaded;
        loaded.reserve(m_frames.size());

        for (std::size_t i = 0; i < m_frames.size(); ++i)
        {
            const std::string path =
                assetsPath(m_frames[i].imagePath);

            std::error_code error;

            const bool exists =
                std::filesystem::is_regular_file(path, error);

            if (error || !exists)
            {
                std::cerr
                    << "Cinematic: image not found: "
                    << path << '\n';

                return false;
            }

            sf::Texture texture;

            if (!texture.loadFromFile(path))
            {
                std::cerr
                    << "Cinematic: failed to load image: "
                    << path << '\n';

                return false;
            }

            const sf::Vector2u size = texture.getSize();

            if (size.x == 0 || size.y == 0)
            {
                std::cerr
                    << "Cinematic: invalid image dimensions: "
                    << path << '\n';

                return false;
            }

            loaded.push_back(std::move(texture));

            std::cout
                << "Cinematic: loaded frame "
                << (i + 1) << "/"
                << m_frames.size() << '\n';
        }

        // Передаём текстуры в основной контейнер
        // только после успешной загрузки всех кадров.
        m_loaded = std::move(loaded);

        m_hasLoadedFrames = true;

        std::cout
            << "Cinematic: all "
            << m_frames.size()
            << " frames loaded successfully.\n";

        return true;
    }

    // --------------------------------------------------
    // Запуск
    // --------------------------------------------------

    void start()
    {
        m_t = 0.f;

        m_index = m_hasLoadedFrames
            ? 0
            : m_frames.size();

        if (!m_hasLoadedFrames)
        {
            std::cerr
                << "Cinematic: cannot start without loaded frames.\n";
        }
    }

    // --------------------------------------------------
    // Следующий кадр
    // --------------------------------------------------

    void nextFrame()
    {
        if (finished())
            return;

        ++m_index;
        m_t = 0.f;

        if (finished())
        {
            std::cout
                << "Cinematic: completed by user.\n";
        }
    }

    // --------------------------------------------------
    // Полный пропуск
    // --------------------------------------------------

    void skip()
    {
        m_index = m_frames.size();
        m_t = 0.f;
    }

    bool finished() const
    {
        return m_index >= m_frames.size();
    }

    // --------------------------------------------------
    // Обновление времени
    // --------------------------------------------------

    void update(float dt)
    {
        if (finished() || dt <= 0.f)
            return;

        m_t += dt;

        while (!finished())
        {
            const float duration =
                std::max(0.01f, m_frames[m_index].duration);

            if (m_t < duration)
                break;

            m_t -= duration;
            ++m_index;
        }

        if (finished())
            m_t = 0.f;
    }

    // --------------------------------------------------
    // Отрисовка
    // --------------------------------------------------

    void draw(sf::RenderWindow& window)
    {
        if (finished() || !m_hasLoadedFrames)
            return;

        const Frame& current = m_frames[m_index];

        const bool hasNext =
            m_index + 1 < m_frames.size();

        float currentAlpha = 1.f;
        float nextAlpha = 0.f;

        // Первое появление синематика.
        if (m_index == 0 && current.fadeIn > 0.f)
        {
            currentAlpha = std::clamp(
                m_t / current.fadeIn,
                0.f,
                1.f
            );
        }

        // Плавный переход между кадрами.
        bool transitioning = false;

        float transitionDuration = 0.f;

        if (hasNext)
        {
            const Frame& next = m_frames[m_index + 1];

            if (current.fadeOut > 0.f && next.fadeIn > 0.f)
            {
                transitionDuration = std::min(
                    current.fadeOut,
                    next.fadeIn
                );
            }
            else
            {
                transitionDuration = std::max(
                    current.fadeOut,
                    next.fadeIn
                );
            }

            transitionDuration = std::min(
                transitionDuration,
                current.duration
            );

            transitioning =
                transitionDuration > 0.f
                && m_t >= current.duration - transitionDuration;
        }

        if (transitioning)
        {
            const float transitionProgress = std::clamp(
                (
                    m_t
                    - (current.duration - transitionDuration)
                ) / transitionDuration,
                0.f,
                1.f
            );

            currentAlpha = 1.f - transitionProgress;
            nextAlpha = transitionProgress;
        }

        // Последний кадр плавно исчезает.
        else if (!hasNext && current.fadeOut > 0.f)
        {
            const float remainingTime =
                current.duration - m_t;

            if (remainingTime < current.fadeOut)
            {
                currentAlpha = std::min(
                    currentAlpha,
                    std::clamp(
                        remainingTime / current.fadeOut,
                        0.f,
                        1.f
                    )
                );
            }
        }

        drawFrame(window, m_index, currentAlpha);

        drawSubtitle(
            window,
            current.subtitle,
            currentAlpha
        );

        if (transitioning)
        {
            drawFrame(
                window,
                m_index + 1,
                nextAlpha
            );

            drawSubtitle(
                window,
                m_frames[m_index + 1].subtitle,
                nextAlpha
            );
        }

        drawSkipHint(window);
    }

private:

    // --------------------------------------------------
    // Отрисовка изображения
    // --------------------------------------------------

    void drawFrame(
        sf::RenderWindow& window,
        std::size_t index,
        float alpha
    )
    {
        if (index >= m_loaded.size() || alpha <= 0.f)
            return;

        const sf::Texture& texture = m_loaded[index];

        const sf::Vector2u textureSize = texture.getSize();

        if (textureSize.x == 0 || textureSize.y == 0)
            return;

        const sf::View& view = window.getView();

        const sf::Vector2f viewSize = view.getSize();
        const sf::Vector2f center = view.getCenter();

        // Масштабирование с заполнением всего экрана.
        // Изображение не растягивается непропорционально.
        const float scale = std::max(
            viewSize.x / static_cast<float>(textureSize.x),
            viewSize.y / static_cast<float>(textureSize.y)
        );

        sf::Sprite sprite(texture);

        sprite.setScale({ scale, scale });

        sprite.setPosition({
            center.x
                - static_cast<float>(textureSize.x) * scale / 2.f,

            center.y
                - static_cast<float>(textureSize.y) * scale / 2.f
        });

        const auto alphaByte =
            static_cast<std::uint8_t>(
                std::clamp(alpha, 0.f, 1.f) * 255.f
            );

        sprite.setColor({
            255,
            255,
            255,
            alphaByte
        });

        window.draw(sprite);
    }

    // --------------------------------------------------
    // Субтитры
    // --------------------------------------------------

    void drawSubtitle(
        sf::RenderWindow& window,
        const wchar_t* text,
        float alpha
    )
    {
        if (text == nullptr || alpha <= 0.f)
            return;

        m_subtitle.setString(text);

        const sf::View& view = window.getView();

        const sf::Vector2f viewSize = view.getSize();
        const sf::Vector2f center = view.getCenter();

        const float subtitleWidth =
            m_subtitle.getLocalBounds().size.x;

        const auto alphaByte =
            static_cast<std::uint8_t>(
                std::clamp(alpha, 0.f, 1.f) * 255.f
            );

        m_subtitle.setFillColor({
            230,
            225,
            200,
            alphaByte
        });

        m_subtitle.setPosition({
            center.x - subtitleWidth / 2.f,
            center.y + viewSize.y / 2.f - 90.f
        });

        window.draw(m_subtitle);
    }

    // --------------------------------------------------
    // Подсказка управления
    // --------------------------------------------------

    void drawSkipHint(sf::RenderWindow& window)
    {
        const sf::View& view = window.getView();

        const sf::Vector2f viewSize = view.getSize();
        const sf::Vector2f center = view.getCenter();

        const float hintWidth =
            m_skipHint.getLocalBounds().size.x;

        m_skipHint.setPosition({
            center.x + viewSize.x / 2.f - hintWidth - 30.f,
            center.y + viewSize.y / 2.f - 35.f
        });

        window.draw(m_skipHint);
    }

private:

    std::vector<Frame> m_frames;

    std::vector<sf::Texture> m_loaded;

    std::size_t m_index = 0;

    float m_t = 0.f;

    bool m_hasLoadedFrames = false;

    sf::Text m_skipHint;
    sf::Text m_subtitle;
};
