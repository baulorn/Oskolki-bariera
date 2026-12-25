#pragma once

#include <SFML/Graphics.hpp>

class SettingsMenu {
public:
    enum class Button { None, ToggleFullscreen, Back };

    explicit SettingsMenu(const sf::Font& font);

    void setFullscreen(bool fullscreen);
    bool isFullscreen() const { return m_fullscreen; }

    Button buttonAt(const sf::Vector2f& mouse) const;
    void update(const sf::Vector2f& mouse);

    void draw(sf::RenderWindow& window) const;

private:
    bool m_fullscreen = false;
    bool m_backHover = false;
    sf::Text m_title;
    sf::Text m_fsLabel;
    sf::Text m_fsState;
    sf::Text m_back;
};
