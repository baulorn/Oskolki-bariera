
#include "PauseMenu.h"
#include "UICommon.h"

namespace
{
    constexpr float WINDOW_WIDTH = 1280.f;
    constexpr float WINDOW_HEIGHT = 720.f;

    constexpr float BUTTON_WIDTH = 300.f;
    constexpr float BUTTON_HEIGHT = 70.f;

    constexpr float BUTTON_X = 490.f;
    constexpr float FIRST_BUTTON_Y = 280.f;
    constexpr float BUTTON_STEP = 90.f;

    constexpr unsigned int BUTTON_TEXT_SIZE = 26;
}

PauseMenu::PauseMenu(const sf::Font& font)
    : m_overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT)),
      m_resume(
          "Oskolki/MainMenu/Buttons/button_frame.png",
          { BUTTON_X, FIRST_BUTTON_Y },
          { BUTTON_WIDTH, BUTTON_HEIGHT },
          font,
          wide(L"Продолжить"),
          0
      ),
      m_settings(
          "Oskolki/MainMenu/Buttons/button_frame.png",
          { BUTTON_X, FIRST_BUTTON_Y + BUTTON_STEP },
          { BUTTON_WIDTH, BUTTON_HEIGHT },
          font,
          wide(L"Настройки"),
          1
      ),
      m_mainMenu(
          "Oskolki/MainMenu/Buttons/button_frame.png",
          { BUTTON_X, FIRST_BUTTON_Y + BUTTON_STEP * 2.f },
          { BUTTON_WIDTH, BUTTON_HEIGHT },
          font,
          wide(L"Главное меню"),
          2
      )
{
    // Затемнение игрового экрана.
    m_overlay.setFillColor(sf::Color(0, 0, 0, 160));

    // Кнопки паузы должны быть сразу видимыми.
    // В отличие от главного меню, здесь нет
    // последовательной анимации появления.
    m_resume.setAlpha(1.f);
    m_settings.setAlpha(1.f);
    m_mainMenu.setAlpha(1.f);

    // Обновляем графическое состояние кнопок.
    m_resume.update({ -1.f, -1.f });
    m_settings.update({ -1.f, -1.f });
    m_mainMenu.update({ -1.f, -1.f });
}

PauseMenu::Action PauseMenu::update(sf::Vector2f mousePos)
{
    m_resume.update(mousePos);
    m_settings.update(mousePos);
    m_mainMenu.update(mousePos);

    return Action::None;
}

PauseMenu::Button PauseMenu::buttonAt(sf::Vector2f mousePos) const
{
    if (m_resume.contains(mousePos))
    {
        return Button::Resume;
    }

    if (m_settings.contains(mousePos))
    {
        return Button::Settings;
    }

    if (m_mainMenu.contains(mousePos))
    {
        return Button::MainMenu;
    }

    return Button::None;
}

void PauseMenu::draw(sf::RenderWindow& window) const
{
    // Сначала затемняем игровой экран.
    window.draw(m_overlay);

    // Затем отображаем кнопки поверх затемнения.
    m_resume.draw(window);
    m_settings.draw(window);
    m_mainMenu.draw(window);
}

void PauseMenu::setLabels(
    const sf::String& resumeLabel,
    const sf::String& settingsLabel,
    const sf::String& mainMenuLabel
)
{
    m_resume.setLabel(resumeLabel);
    m_settings.setLabel(settingsLabel);
    m_mainMenu.setLabel(mainMenuLabel);
}
