
#pragma once

#include <SFML/Graphics.hpp>

#include <memory>
#include <string>

class IntroVideo
{
public:
    IntroVideo();
    ~IntroVideo();

    IntroVideo(const IntroVideo&) = delete;
    IntroVideo& operator=(const IntroVideo&) = delete;

    bool load(const std::string& filePath);

    void start();
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    void skip();

    bool finished() const;
    bool loaded() const;

private:
    class Impl;
    std::unique_ptr<Impl> m_impl;
};
