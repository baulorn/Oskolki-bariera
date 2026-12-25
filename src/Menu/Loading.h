
#pragma once

// Loading.h
// Экран загрузки с контролем выполнения шагов и обработкой ошибок.

#include "Menu/UICommon.h"

#include <algorithm>
#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class LoadingScreen
{
public:
    struct Step
    {
        sf::String label;
        std::function<void()> work;
        float minDuration = 0.8f;
    };

    explicit LoadingScreen(const sf::Font& font)
        : m_title(font, wide(L"Загрузка"), 34)
        , m_label(font, wide(L""), 22)
        , m_errorText(font, wide(L"Нажмите Esc, чтобы вернуться в меню."), 19)
    {
        m_title.setFillColor(sf::Color(220, 220, 235));

        m_label.setFillColor(sf::Color(180, 180, 195));

        m_errorText.setFillColor(sf::Color(220, 120, 120));

        m_barBack.setSize({ 600.f, 16.f });
        m_barBack.setPosition({ 340.f, 610.f });
        m_barBack.setFillColor(sf::Color(35, 32, 45));
        m_barBack.setOutlineColor(sf::Color(90, 110, 150));
        m_barBack.setOutlineThickness(1.f);

        m_barFill.setSize({ 0.f, 16.f });
        m_barFill.setPosition({ 340.f, 610.f });
        m_barFill.setFillColor(sf::Color(110, 170, 230));

        centerTitle();
        centerLabel();
        centerErrorText();
    }

    void addStep(
        const wchar_t* label,
        std::function<void()> work,
        float minDuration = 0.8f
    )
    {
        m_steps.push_back({
            wide(label),
            std::move(work),
            std::max(0.f, minDuration)
        });
    }

    void start()
    {
        m_current = 0;
        m_stepTime = 0.f;

        m_started = true;
        m_failed = false;
        m_workExecuted = false;

        m_errorMessage.clear();

        m_barFill.setSize({ 0.f, 16.f });

        if (m_steps.empty())
        {
            m_label.setString(wide(L"Загрузка завершена."));
        }
        else
        {
            m_label.setString(m_steps.front().label);
        }

        centerLabel();
    }

    // true — все шаги успешно выполнены.
    bool update(float dt)
    {
        if (!m_started || m_failed)
            return false;

        if (m_current >= m_steps.size())
            return true;

        dt = std::max(0.f, dt);

        Step& step = m_steps[m_current];

        // Выполняем работу только один раз.
        if (!m_workExecuted)
        {
            m_workExecuted = true;

            try
            {
                if (step.work)
                    step.work();
            }
            catch (const std::exception& exception)
            {
                fail(exception.what());
                return false;
            }
            catch (...)
            {
                fail("Unknown loading error.");
                return false;
            }
        }

        m_stepTime += dt;

        if (m_stepTime >= step.minDuration)
        {
            ++m_current;

            m_stepTime = 0.f;
            m_workExecuted = false;

            if (m_current < m_steps.size())
            {
                m_label.setString(m_steps[m_current].label);
            }
            else
            {
                m_label.setString(wide(L"Загрузка завершена."));
            }

            centerLabel();
        }

        updateProgress();

        return m_current >= m_steps.size();
    }

    bool failed() const
    {
        return m_failed;
    }

    const std::string& errorMessage() const
    {
        return m_errorMessage;
    }

    void draw(sf::RenderWindow& window) const
    {
        window.draw(m_title);
        window.draw(m_label);

        if (m_failed)
        {
            window.draw(m_errorText);
            return;
        }

        window.draw(m_barBack);
        window.draw(m_barFill);
    }

private:
    void fail(const std::string& message)
    {
        m_failed = true;
        m_errorMessage = message;

        m_label.setString(
            wide(L"Не удалось загрузить ресурсы игры.")
        );

        std::cerr
            << "LoadingScreen: loading failed: "
            << message << '\n';

        centerLabel();
    }

    void updateProgress()
    {
        float progress = 1.f;

        if (!m_steps.empty())
        {
            const float currentStepProgress =
                m_current < m_steps.size()
                ? (
                    m_steps[m_current].minDuration > 0.f
                    ? std::clamp(
                        m_stepTime / m_steps[m_current].minDuration,
                        0.f,
                        1.f
                    )
                    : 1.f
                )
                : 0.f;

            progress =
                (
                    static_cast<float>(m_current)
                    + currentStepProgress
                )
                / static_cast<float>(m_steps.size());
        }

        progress = std::clamp(progress, 0.f, 1.f);

        m_barFill.setSize({
            600.f * progress,
            16.f
        });
    }

    void centerTitle()
    {
        const float width =
            m_title.getLocalBounds().size.x;

        m_title.setPosition({
            640.f - width / 2.f,
            280.f
        });
    }

    void centerLabel()
    {
        const float width =
            m_label.getLocalBounds().size.x;

        m_label.setPosition({
            640.f - width / 2.f,
            560.f
        });
    }

    void centerErrorText()
    {
        const float width =
            m_errorText.getLocalBounds().size.x;

        m_errorText.setPosition({
            640.f - width / 2.f,
            650.f
        });
    }

private:
    std::vector<Step> m_steps;

    std::size_t m_current = 0;

    float m_stepTime = 0.f;

    bool m_started = false;
    bool m_failed = false;
    bool m_workExecuted = false;

    std::string m_errorMessage;

    sf::Text m_title;
    sf::Text m_label;
    sf::Text m_errorText;

    sf::RectangleShape m_barBack;
    sf::RectangleShape m_barFill;
};
