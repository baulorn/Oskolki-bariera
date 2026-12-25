#include "SettingsMenu.h"
#include "UICommon.h"

SettingsMenu::SettingsMenu(const sf::Font& font)
    : m_fullscreen(false),
      m_backHover(false),
      m_title(font, wide(L"Настройки"), 44),
      m_fsLabel(font, wide(L"Полный экран"), 30),
      m_fsState(font, wide(L"ВЫКЛ"), 30),
      m_back(font, wide(L"Назад"), 30) {
    m_title.setFillColor(sf::Color(230, 210, 160));
    m_title.setPosition(sf::Vector2f(440.f, 140.f));

    m_fsLabel.setFillColor(sf::Color::White);
    m_fsLabel.setPosition(sf::Vector2f(430.f, 300.f));

    m_fsState.setFillColor(sf::Color(200, 180, 140));
    m_fsState.setPosition(sf::Vector2f(700.f, 300.f));

    m_back.setFillColor(sf::Color::White);
    m_back.setPosition(sf::Vector2f(590.f, 490.f));
}

void SettingsMenu::setFullscreen(bool fullscreen) {
    m_fullscreen = fullscreen;
    m_fsState.setString(fullscreen ? wide(L"ВКЛ") : wide(L"ВЫКЛ"));
}

SettingsMenu::Button SettingsMenu::buttonAt(const sf::Vector2f& mouse) const {
    if (m_fsLabel.getGlobalBounds().contains(mouse) ||
        m_fsState.getGlobalBounds().contains(mouse)) {
        return Button::ToggleFullscreen;
    }
    if (m_back.getGlobalBounds().contains(mouse)) {
        return Button::Back;
    }
    return Button::None;
}

void SettingsMenu::update(const sf::Vector2f& mouse) {
    m_backHover = m_back.getGlobalBounds().contains(mouse);
    m_back.setFillColor(m_backHover ? sf::Color(255, 220, 160)
                                    : sf::Color::White);
}

void SettingsMenu::draw(sf::RenderWindow& window) const {
    window.draw(m_title);
    window.draw(m_fsLabel);
    window.draw(m_fsState);
    window.draw(m_back);
}
