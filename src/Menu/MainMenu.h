
#pragma once

#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

#include "MenuButton.h"

class MainMenu {
public:
    enum class Action {
        None,
        Continue,
        NewGame,
        Load,
        Settings,
        Exit
    };

    enum class Button {
        None,
        Continue,
        NewGame,
        Load,
        Settings,
        Exit
    };

    MainMenu(const sf::Font& font);

    Action update(sf::Vector2f mousePos);
    Button buttonAt(sf::Vector2f mousePos) const;

    void draw(sf::RenderWindow& window) const;

    void setLabels(
        const sf::String& continueLabel,
        const sf::String& newGameLabel,
        const sf::String& loadLabel,
        const sf::String& settingsLabel,
        const sf::String& exitLabel
    );

private:
    sf::Texture m_bgTexture;
    std::optional<sf::Sprite> m_bgSprite;

    sf::Texture m_logoTexture;
    std::optional<sf::Sprite> m_logoSprite;

    float m_bgCover = 0.f;
    sf::Vector2u m_bgSize{};

    std::optional<MenuButton> m_continue;

    MenuButton m_newGame;
    MenuButton m_load;
    MenuButton m_settings;
    MenuButton m_exit;

    sf::Clock m_clock;
    bool m_animationStarted = false;
};
