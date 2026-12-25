
#pragma once

// PauseMenu.h — меню паузы

#include <SFML/Graphics.hpp>

#include "MenuButton.h"

class PauseMenu
{
public:
    enum class Action
    {
        None,
        Resume,
        Settings,
        MainMenu
    };

    enum class Button
    {
        None,
        Resume,
        Settings,
        MainMenu
    };

    explicit PauseMenu(const sf::Font& font);

    Action update(sf::Vector2f mousePos);

    Button buttonAt(sf::Vector2f mousePos) const;

    void draw(sf::RenderWindow& window) const;

    // Обновление подписей при смене языка.
    void setLabels(
        const sf::String& resumeLabel,
        const sf::String& settingsLabel,
        const sf::String& mainMenuLabel
    );

private:
    sf::RectangleShape m_overlay;

    MenuButton m_resume;
    MenuButton m_settings;
    MenuButton m_mainMenu;
};
