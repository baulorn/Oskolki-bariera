
#pragma once

// ChapterScreen.h
// Титульный экран главы с плавным появлением и исчезновением.

#include "Menu/UICommon.h"

#include <algorithm>
#include <cstdint>

class ChapterScreen
{
public:
    explicit ChapterScreen(const sf::Font& font)
        : m_num(font, wide(L"Глава 1"), 56)
        , m_name(font, wide(L"Тени над цитаделью"), 30)
    {
        m_num.setFillColor(sf::Color(230, 225, 160, 0));
        m_name.setFillColor(sf::Color(200, 200, 215, 0));

        centerTexts();
    }

    void start()
    {
        m_t = 0.f;
        update(0.f);
    }

    bool finished() const
    {
        return m_t >= m_total;
    }

    void update(float dt)
    {
        if (finished())
            return;

        m_t = std::min(
            m_t + std::max(dt, 0.f),
            m_total
        );

        float alpha = 1.f;

        // Плавное появление.
        if (m_t < m_fadeDuration)
        {
            alpha = m_t / m_fadeDuration;
        }

        // Плавное исчезновение.
        const float remainingTime = m_total - m_t;

        if (remainingTime < m_fadeDuration)
        {
            alpha = std::min(
                alpha,
                remainingTime / m_fadeDuration
            );
        }

        alpha = std::clamp(alpha, 0.f, 1.f);

        const auto alphaByte =
            static_cast<std::uint8_t>(255.f * alpha);

        m_num.setFillColor({
            230, 225, 160, alphaByte
        });

        m_name.setFillColor({
            200, 200, 215, alphaByte
        });
    }

    void draw(sf::RenderWindow& window) const
    {
        window.draw(m_num);
        window.draw(m_name);
    }

private:
    void centerTexts()
    {
        const float numWidth =
            m_num.getLocalBounds().size.x;

        const float nameWidth =
            m_name.getLocalBounds().size.x;

        m_num.setPosition({
            640.f - numWidth / 2.f,
            300.f
        });

        m_name.setPosition({
            640.f - nameWidth / 2.f,
            380.f
        });
    }

private:
    sf::Text m_num;
    sf::Text m_name;

    float m_t = 0.f;

    static constexpr float m_total = 4.f;
    static constexpr float m_fadeDuration = 1.f;
};
