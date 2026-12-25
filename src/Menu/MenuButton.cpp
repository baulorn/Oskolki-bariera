
#include "MenuButton.h"
#include "UICommon.h"

#include <algorithm>
#include <cstdint>
#include <iostream>

namespace
{
    constexpr unsigned int LABEL_SIZE = 26;
    constexpr float OUTLINE_THICKNESS = 1.6f;
    constexpr float PRESSED_OFFSET = 3.0f;
    constexpr float INTERACTION_ALPHA = 0.9f;

    constexpr sf::Color NORMAL_TEXT_COLOR(235, 240, 250);
    constexpr sf::Color HOVER_TEXT_COLOR(255, 250, 210);
    constexpr sf::Color HOVER_SPRITE_COLOR(255, 230, 180);
}

MenuButton::MenuButton(
    const std::string& texturePath,
    sf::Vector2f position,
    sf::Vector2f size,
    const sf::Font& font,
    const sf::String& label,
    int action
)
    : m_sprite(m_texture)
    , m_label(font, label, LABEL_SIZE)
    , m_position(position)
    , m_size(size)
    , m_action(action)
{
    if (loadTexture(texturePath, m_texture))
    {
        const sf::Vector2u textureSize = m_texture.getSize();

        if (textureSize.x > 0 && textureSize.y > 0)
        {
            m_sprite.setTexture(m_texture, true);
            m_sprite.setPosition(position);

            m_sprite.setScale({
                size.x / static_cast<float>(textureSize.x),
                size.y / static_cast<float>(textureSize.y)
            });
        }
        else
        {
            std::cerr << "MenuButton: texture has invalid dimensions: "
                      << texturePath << '\n';
        }
    }
    else
    {
        std::cerr << "MenuButton: texture not found: "
                  << texturePath << '\n';
    }

    m_label.setFillColor(NORMAL_TEXT_COLOR);
    m_label.setOutlineColor(sf::Color::Black);
    m_label.setOutlineThickness(OUTLINE_THICKNESS);
    m_label.setCharacterSize(LABEL_SIZE);

    setLabel(label);
}

int MenuButton::getAction() const
{
    return m_action;
}

void MenuButton::setAlpha(float alpha)
{
    m_alpha = std::clamp(alpha, 0.f, 1.f);
}

float MenuButton::getAlpha() const
{
    return m_alpha;
}

void MenuButton::setPressed(bool pressed)
{
    m_pressed = pressed;
}

void MenuButton::setLabel(const sf::String& label)
{
    m_label.setString(label);

    const sf::FloatRect bounds = m_label.getLocalBounds();

    m_label.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

    const float offset = m_pressed ? PRESSED_OFFSET : 0.f;

    m_label.setPosition({
        m_position.x + m_size.x / 2.f,
        m_position.y + m_size.y / 2.f + offset
    });
}

void MenuButton::setPosition(sf::Vector2f position)
{
    m_position = position;

    const float offset = m_pressed ? PRESSED_OFFSET : 0.f;

    m_sprite.setPosition({
        position.x,
        position.y + offset
    });

    m_label.setPosition({
        position.x + m_size.x / 2.f,
        position.y + m_size.y / 2.f + offset
    });
}

void MenuButton::update(sf::Vector2f mousePos)
{
    m_hover = m_alpha > INTERACTION_ALPHA && contains(mousePos);

    const auto alpha = static_cast<std::uint8_t>(
        255.f * m_alpha
    );

    sf::Color spriteColor = m_hover
        ? HOVER_SPRITE_COLOR
        : sf::Color::White;

    spriteColor.a = alpha;
    m_sprite.setColor(spriteColor);

    sf::Color textColor = m_hover
        ? HOVER_TEXT_COLOR
        : NORMAL_TEXT_COLOR;

    textColor.a = alpha;
    m_label.setFillColor(textColor);

    sf::Color outlineColor = sf::Color::Black;
    outlineColor.a = alpha;
    m_label.setOutlineColor(outlineColor);

    const float offset = m_pressed ? PRESSED_OFFSET : 0.f;

    m_sprite.setPosition({
        m_position.x,
        m_position.y + offset
    });

    m_label.setPosition({
        m_position.x + m_size.x / 2.f,
        m_position.y + m_size.y / 2.f + offset
    });
}

bool MenuButton::contains(sf::Vector2f mousePos) const
{
    if (m_alpha <= INTERACTION_ALPHA)
        return false;

    return mousePos.x >= m_position.x
        && mousePos.x <= m_position.x + m_size.x
        && mousePos.y >= m_position.y
        && mousePos.y <= m_position.y + m_size.y;
}

void MenuButton::draw(sf::RenderWindow& window) const
{
    if (m_alpha <= 0.f)
        return;

    window.draw(m_sprite);
    window.draw(m_label);
}
