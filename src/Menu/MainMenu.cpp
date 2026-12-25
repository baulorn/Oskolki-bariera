
#include "MainMenu.h"
#include "UICommon.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <system_error>

namespace
{
    constexpr float WINDOW_WIDTH = 1280.f;
    constexpr float WINDOW_HEIGHT = 720.f;

    constexpr float LOGO_FADE_TIME = 1.5f;
    constexpr float BUTTON_FADE_DELAY = 0.35f;
    constexpr float BUTTON_FADE_TIME = 1.2f;

    constexpr float BACKGROUND_ZOOM_MAX = 1.08f;
    constexpr float BACKGROUND_ZOOM_SPEED = 0.02f;
    constexpr float PI = 3.14159265f;

    constexpr float LOGO_WIDTH = 300.f;
    constexpr float LOGO_CENTER_X = 220.f;
    constexpr float LOGO_Y = 10.f;

    constexpr float BUTTON_X = 60.f;
    constexpr float BUTTON_WIDTH = 300.f;
    constexpr float BUTTON_HEIGHT = 56.f;
    constexpr float BUTTON_STEP = 64.f;
    constexpr float FIRST_BUTTON_Y = 325.f;

    constexpr sf::Color FALLBACK_BACKGROUND_COLOR(30, 25, 35);

    std::filesystem::path findSaveFile()
    {
        std::error_code error;

        // Сначала проверяем текущую рабочую директорию.
        const std::filesystem::path current =
            std::filesystem::current_path(error);

        if (!error)
        {
            const std::filesystem::path candidate =
                current / "saves" / "save.dat";

            if (std::filesystem::is_regular_file(candidate, error)
                && !error)
            {
                return candidate;
            }
        }

        // Затем ищем рядом с exe и выше.
        std::filesystem::path currentDir =
            UICommon::executableDirectory();

        for (int level = 0;
             level < 5 && !currentDir.empty();
             ++level)
        {
            const std::filesystem::path candidate =
                currentDir / "saves" / "save.dat";

            error.clear();

            if (std::filesystem::is_regular_file(candidate, error)
                && !error)
            {
                return candidate;
            }

            const std::filesystem::path parent =
                currentDir.parent_path();

            if (parent.empty() || parent == currentDir)
                break;

            currentDir = parent;
        }

        return std::filesystem::path("saves") / "save.dat";
    }
}

MainMenu::MainMenu(const sf::Font& font)
    : m_newGame(
        "Oskolki/MainMenu/Buttons/button_frame.png",
        { BUTTON_X, FIRST_BUTTON_Y },
        { BUTTON_WIDTH, BUTTON_HEIGHT },
        font,
        wide(L"Новая игра"),
        0
    )
    , m_load(
        "Oskolki/MainMenu/Buttons/button_frame.png",
        { BUTTON_X, FIRST_BUTTON_Y + BUTTON_STEP },
        { BUTTON_WIDTH, BUTTON_HEIGHT },
        font,
        wide(L"Загрузить игру"),
        2
    )
    , m_settings(
        "Oskolki/MainMenu/Buttons/button_frame.png",
        { BUTTON_X, FIRST_BUTTON_Y + BUTTON_STEP * 2.f },
        { BUTTON_WIDTH, BUTTON_HEIGHT },
        font,
        wide(L"Настройки"),
        3
    )
    , m_exit(
        "Oskolki/MainMenu/Buttons/button_frame.png",
        { BUTTON_X, FIRST_BUTTON_Y + BUTTON_STEP * 3.f },
        { BUTTON_WIDTH, BUTTON_HEIGHT },
        font,
        wide(L"Выход"),
        4
    )
{
    // Проверяем наличие сохранения.
    const std::filesystem::path savePath =
        findSaveFile();

    std::error_code fileError;

    const bool hasSave =
        std::filesystem::is_regular_file(savePath, fileError)
        && !fileError;

    if (hasSave)
    {
        m_continue.emplace(
            "Oskolki/MainMenu/Buttons/button_frame.png",
            sf::Vector2f(BUTTON_X, FIRST_BUTTON_Y),
            sf::Vector2f(BUTTON_WIDTH, BUTTON_HEIGHT),
            font,
            wide(L"Продолжить"),
            1
        );

        // Освобождаем место под кнопку «Продолжить».
        m_newGame.setPosition({
            BUTTON_X,
            FIRST_BUTTON_Y + BUTTON_STEP
        });

        m_load.setPosition({
            BUTTON_X,
            FIRST_BUTTON_Y + BUTTON_STEP * 2.f
        });

        m_settings.setPosition({
            BUTTON_X,
            FIRST_BUTTON_Y + BUTTON_STEP * 3.f
        });

        m_exit.setPosition({
            BUTTON_X,
            FIRST_BUTTON_Y + BUTTON_STEP * 4.f
        });
    }

    // Загрузка фонового изображения.
    if (loadTexture("Oskolki/MainMenu/menu.png", m_bgTexture))
    {
        const sf::Vector2u textureSize =
            m_bgTexture.getSize();

        if (textureSize.x > 0 && textureSize.y > 0)
        {
            m_bgSprite.emplace(m_bgTexture);
            m_bgSize = textureSize;

            m_bgCover = std::max(
                WINDOW_WIDTH / static_cast<float>(textureSize.x),
                WINDOW_HEIGHT / static_cast<float>(textureSize.y)
            );

            m_bgSprite->setScale({
                m_bgCover,
                m_bgCover
            });

            m_bgSprite->setPosition({
                (WINDOW_WIDTH -
                    static_cast<float>(textureSize.x) * m_bgCover) / 2.f,

                (WINDOW_HEIGHT -
                    static_cast<float>(textureSize.y) * m_bgCover) / 2.f
            });
        }
        else
        {
            std::cerr
                << "MainMenu: background has invalid dimensions\n";
        }
    }
    else
    {
        std::cerr
            << "MainMenu: background not found\n";
    }

    // Загрузка логотипа.
    if (loadTexture("Oskolki/MainMenu/logo.png", m_logoTexture))
    {
        const sf::Vector2u textureSize =
            m_logoTexture.getSize();

        if (textureSize.x > 0 && textureSize.y > 0)
        {
            m_logoSprite.emplace(m_logoTexture);

            const float scale =
                LOGO_WIDTH / static_cast<float>(textureSize.x);

            m_logoSprite->setScale({
                scale,
                scale
            });

            m_logoSprite->setPosition({
                LOGO_CENTER_X -
                    static_cast<float>(textureSize.x) * scale / 2.f,

                LOGO_Y
            });

            m_logoSprite->setColor({
                255, 255, 255, 0
            });
        }
        else
        {
            std::cerr
                << "MainMenu: logo has invalid dimensions\n";
        }
    }
    else
    {
        std::cerr
            << "MainMenu: logo not found\n";
    }
}

// Обновление подписей кнопок при смене языка.
void MainMenu::setLabels(
    const sf::String& continueLabel,
    const sf::String& newGameLabel,
    const sf::String& loadLabel,
    const sf::String& settingsLabel,
    const sf::String& exitLabel
)
{
    if (m_continue)
        m_continue->setLabel(continueLabel);

    m_newGame.setLabel(newGameLabel);
    m_load.setLabel(loadLabel);
    m_settings.setLabel(settingsLabel);
    m_exit.setLabel(exitLabel);
}

MainMenu::Action MainMenu::update(sf::Vector2f mousePos)
{
    // Запускаем анимацию при первом обновлении меню,
    // а не при создании объекта MainMenu.
    if (!m_animationStarted)
    {
        m_clock.restart();
        m_animationStarted = true;
    }

    const float elapsedTime =
        static_cast<float>(
            m_clock.getElapsedTime().asSeconds()
        );

    // Последовательное появление кнопок.
    auto updateButtonFade = [&](MenuButton& button, int index)
    {
        const float startTime =
            LOGO_FADE_TIME +
            static_cast<float>(index) * BUTTON_FADE_DELAY;

        const float alpha = std::clamp(
            (elapsedTime - startTime) / BUTTON_FADE_TIME,
            0.f,
            1.f
        );

        button.setAlpha(alpha);
        button.update(mousePos);
    };

    int buttonIndex = 0;

    if (m_continue)
        updateButtonFade(*m_continue, buttonIndex++);

    updateButtonFade(m_newGame, buttonIndex++);
    updateButtonFade(m_load, buttonIndex++);
    updateButtonFade(m_settings, buttonIndex++);
    updateButtonFade(m_exit, buttonIndex++);

    // Появление логотипа.
    if (m_logoSprite)
    {
        const float alpha = std::clamp(
            elapsedTime / LOGO_FADE_TIME,
            0.f,
            1.f
        );

        const auto opacity =
            static_cast<std::uint8_t>(255.f * alpha);

        m_logoSprite->setColor({
            255, 255, 255, opacity
        });
    }

    // Медленное приближение и отдаление фона.
    if (m_bgSprite)
    {
        const float phase =
            elapsedTime * BACKGROUND_ZOOM_SPEED * PI;

        const float zoomFactor =
            1.f + (BACKGROUND_ZOOM_MAX - 1.f)
            * (0.5f - 0.5f * std::cos(phase));

        const float zoom =
            m_bgCover * zoomFactor;

        m_bgSprite->setScale({
            zoom,
            zoom
        });

        m_bgSprite->setPosition({
            (WINDOW_WIDTH -
                static_cast<float>(m_bgSize.x) * zoom) / 2.f,

            (WINDOW_HEIGHT -
                static_cast<float>(m_bgSize.y) * zoom) / 2.f
        });
    }

    return Action::None;
}

MainMenu::Button MainMenu::buttonAt(sf::Vector2f mousePos) const
{
    if (m_continue && m_continue->contains(mousePos))
        return Button::Continue;

    if (m_newGame.contains(mousePos))
        return Button::NewGame;

    if (m_load.contains(mousePos))
        return Button::Load;

    if (m_settings.contains(mousePos))
        return Button::Settings;

    if (m_exit.contains(mousePos))
        return Button::Exit;

    return Button::None;
}

void MainMenu::draw(sf::RenderWindow& window) const
{
    // Фон.
    if (m_bgSprite)
    {
        window.draw(*m_bgSprite);
    }
    else
    {
        sf::RectangleShape background({
            WINDOW_WIDTH,
            WINDOW_HEIGHT
        });

        background.setFillColor(FALLBACK_BACKGROUND_COLOR);
        window.draw(background);
    }

    // Логотип.
    if (m_logoSprite)
        window.draw(*m_logoSprite);

    // Кнопки.
    if (m_continue)
        m_continue->draw(window);

    m_newGame.draw(window);
    m_load.draw(window);
    m_settings.draw(window);
    m_exit.draw(window);
}
