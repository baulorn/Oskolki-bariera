
#pragma once

// MenuButton.h
// Кнопка меню с текстурой, подсветкой,
// анимацией прозрачности и привязанным действием.

#include <string>

#include <SFML/Graphics.hpp>

class MenuButton
{
public:
    MenuButton(
        const std::string& texturePath,
        sf::Vector2f position,
        sf::Vector2f size,
        const sf::Font& font,
        const sf::String& label,
        int action = -1
    );

    // Обновление состояния кнопки.
    void update(sf::Vector2f mousePos);

    // Проверка положения курсора.
    bool contains(sf::Vector2f mousePos) const;

    // Отрисовка кнопки.
    void draw(sf::RenderWindow& window) const;

    // Изменение положения кнопки.
    void setPosition(sf::Vector2f position);

    // Изменение текста кнопки без её пересоздания.
    void setLabel(const sf::String& label);

    // Получение действия кнопки.
    // 0 — новая игра
    // 1 — продолжить
    // 2 — загрузить игру
    // 3 — настройки
    // 4 — выход
    int getAction() const;

    // Управление прозрачностью (0.0–1.0).
    void setAlpha(float alpha);

    float getAlpha() const;

    // Установка состояния нажатия.
    void setPressed(bool pressed);

private:
    // Графические ресурсы.
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    sf::Text m_label;

    // Геометрия кнопки.
    sf::Vector2f m_position{};
    sf::Vector2f m_size{};

    // Состояние кнопки.
    bool m_hover = false;
    bool m_pressed = false;

    float m_alpha = 0.f;

    int m_action = -1;
};
