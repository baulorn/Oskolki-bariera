
// Oskolki Barera — main.cpp
// Главный цикл приложения и управление игровыми экранами.
// C++17 / SFML 3.1.0

#include "Menu/MainMenu.h"
#include "Menu/UICommon.h"
#include "Menu/PauseMenu.h"
#include "Menu/IntroVideo.h"
#include "Menu/Loading.h"
#include "Menu/Cinematic.h"
#include "Menu/ChapterScreen.h"
#include "Localization/LanguageManager.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <string>
#include <system_error>
#include <stdexcept>

namespace
{
    constexpr unsigned int WINDOW_WIDTH = 1280;
    constexpr unsigned int WINDOW_HEIGHT = 720;

    constexpr float MAX_DELTA_TIME = 0.05f;

    constexpr float INTRO_FADE_OUT_DURATION = 0.8f;
    constexpr float MENU_FADE_IN_DURATION = 1.2f;

    constexpr float INTRO_TRANSITION_DURATION =
        INTRO_FADE_OUT_DURATION + MENU_FADE_IN_DURATION;

    constexpr const char* WINDOW_TITLE = "Oskolki Barera";
    constexpr const char* CONFIG_FILE = "config.json";

    // --------------------------------------------------
    // Поиск файлов
    // --------------------------------------------------

    std::filesystem::path findFile(const std::string& fileName)
    {
        std::error_code error;

        const std::filesystem::path current =
            std::filesystem::current_path(error);

        if (!error)
        {
            const std::filesystem::path candidate =
                current / fileName;

            error.clear();

            if (std::filesystem::is_regular_file(candidate, error)
                && !error)
            {
                return candidate;
            }
        }

        std::filesystem::path currentDir =
            UICommon::executableDirectory();

        for (int level = 0;
             level < 5 && !currentDir.empty();
             ++level)
        {
            const std::filesystem::path candidate =
                currentDir / fileName;

            error.clear();

            if (std::filesystem::is_regular_file(candidate, error)
                && !error)
            {
                return candidate;
            }

            const std::filesystem::path parent =
                currentDir.parent_path();

            if (parent.empty() || parent == currentDir)
            {
                break;
            }

            currentDir = parent;
        }

        return std::filesystem::path(fileName);
    }

    // --------------------------------------------------
    // Настройки игры
    // --------------------------------------------------

    struct GameConfig
    {
        bool fullscreen = false;
        float volume = 50.f;
    };

    std::string trim(const std::string& value)
    {
        const auto first = value.find_first_not_of(" \t\r\n");

        if (first == std::string::npos)
        {
            return {};
        }

        const auto last = value.find_last_not_of(" \t\r\n");

        return value.substr(0, last - first + 1);
    }

    std::optional<std::string> getJsonValue(
        const std::string& content,
        const std::string& key)
    {
        const std::string searchKey = "\"" + key + "\"";

        const std::size_t keyPosition =
            content.find(searchKey);

        if (keyPosition == std::string::npos)
        {
            return std::nullopt;
        }

        const std::size_t colonPosition =
            content.find(':', keyPosition + searchKey.size());

        if (colonPosition == std::string::npos)
        {
            return std::nullopt;
        }

        const std::size_t valueStart =
            content.find_first_not_of(" \t\r\n", colonPosition + 1);

        if (valueStart == std::string::npos)
        {
            return std::nullopt;
        }

        const std::size_t valueEnd =
            content.find_first_of(",}\r\n", valueStart);

        if (valueEnd == std::string::npos)
        {
            return trim(content.substr(valueStart));
        }

        return trim(content.substr(
            valueStart,
            valueEnd - valueStart
        ));
    }

    GameConfig loadGameConfig()
    {
        GameConfig config;

        const std::filesystem::path configPath =
            findFile(CONFIG_FILE);

        std::ifstream file(configPath, std::ios::binary);

        if (!file.is_open())
        {
            return config;
        }

        const std::string content{
            std::istreambuf_iterator<char>(file),
            std::istreambuf_iterator<char>()
        };

        if (file.bad())
        {
            std::cerr
                << "main: ошибка чтения config.json\n";

            return config;
        }

        // Полноэкранный режим.

        const auto fullscreenValue =
            getJsonValue(content, "fullscreen");

        if (fullscreenValue.has_value())
        {
            std::string value = *fullscreenValue;

            std::transform(
                value.begin(),
                value.end(),
                value.begin(),
                [](unsigned char character)
                {
                    return static_cast<char>(
                        std::tolower(character)
                    );
                }
            );

            if (value == "true")
            {
                config.fullscreen = true;
            }
            else if (value == "false")
            {
                config.fullscreen = false;
            }
            else
            {
                std::cerr
                    << "main: некорректное значение fullscreen "
                    << "в config.json\n";
            }
        }

        // Громкость.

        const auto volumeValue =
            getJsonValue(content, "volume");

        if (volumeValue.has_value())
        {
            char* end = nullptr;

            const float volume =
                std::strtof(volumeValue->c_str(), &end);

            if (end != volumeValue->c_str()
                && *end == '\0'
                && std::isfinite(volume))
            {
                config.volume =
                    std::clamp(volume, 0.f, 100.f);
            }
            else
            {
                std::cerr
                    << "main: некорректное значение volume "
                    << "в config.json\n";
            }
        }

        return config;
    }

    bool saveGameConfig(const GameConfig& config)
    {
        const std::filesystem::path configPath =
            findFile(CONFIG_FILE);

        std::ofstream file(
            configPath,
            std::ios::binary | std::ios::trunc
        );

        if (!file.is_open())
        {
            std::cerr
                << "main: не удалось сохранить config.json: "
                << configPath.string()
                << '\n';

            return false;
        }

        file << "{\n"
             << "    \"fullscreen\": "
             << (config.fullscreen ? "true" : "false")
             << ",\n"
             << "    \"volume\": "
             << config.volume
             << "\n"
             << "}\n";

        if (!file.good())
        {
            std::cerr
                << "main: ошибка записи config.json\n";

            return false;
        }

        return true;
    }

    // --------------------------------------------------
    // Игровые экраны
    // --------------------------------------------------

    enum class Screen
    {
        Intro,
        IntroTransition,
        Menu,
        Loading,
        Cinematic,
        Chapter,
        Gameplay,
        Pause,
        Settings
    };

    // --------------------------------------------------
    // Фиксированное игровое разрешение с сохранением
    // пропорций при изменении размера окна.
    // --------------------------------------------------

    sf::View makeGameView(sf::Vector2u windowSize)
    {
        sf::View view(
            sf::FloatRect(
                { 0.f, 0.f },
                {
                    static_cast<float>(WINDOW_WIDTH),
                    static_cast<float>(WINDOW_HEIGHT)
                }
            )
        );

        if (windowSize.x == 0 || windowSize.y == 0)
        {
            return view;
        }

        const float windowRatio =
            static_cast<float>(windowSize.x)
            / static_cast<float>(windowSize.y);

        const float gameRatio =
            static_cast<float>(WINDOW_WIDTH)
            / static_cast<float>(WINDOW_HEIGHT);

        sf::FloatRect viewport(
            { 0.f, 0.f },
            { 1.f, 1.f }
        );

        if (windowRatio > gameRatio)
        {
            const float width = gameRatio / windowRatio;

            viewport.position.x = (1.f - width) / 2.f;
            viewport.size.x = width;
        }
        else
        {
            const float height = windowRatio / gameRatio;

            viewport.position.y = (1.f - height) / 2.f;
            viewport.size.y = height;
        }

        view.setViewport(viewport);

        return view;
    }

    sf::RenderWindow makeWindow(bool fullscreen)
    {
        sf::RenderWindow window;

        if (fullscreen)
        {
            window.create(
                sf::VideoMode::getDesktopMode(),
                WINDOW_TITLE,
                sf::State::Fullscreen
            );
        }
        else
        {
            window.create(
                sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }),
                WINDOW_TITLE
            );
        }

        window.setView(makeGameView(window.getSize()));

        window.setVerticalSyncEnabled(true);
        window.setKeyRepeatEnabled(false);

        return window;
    }

    sf::Vector2f mouseWorld(const sf::RenderWindow& window)
    {
        return window.mapPixelToCoords(
            sf::Mouse::getPosition(window)
        );
    }

    // --------------------------------------------------
    // Загрузка игры
    // --------------------------------------------------

    void startLoading(
        std::optional<LoadingScreen>& loading,
        sf::Font& font,
        Cinematic& cinematic)
    {
        loading.emplace(font);

        loading->addStep(
            L"Пробуждение барьера…",
            [&cinematic]()
            {
                if (!cinematic.loadAssets())
                {
                    throw std::runtime_error(
                        "Failed to load cinematic frames."
                    );
                }
            },
            1.2f
        );

        loading->addStep(
            L"Чтение хроник…",
            []()
            {
                // Позже здесь будет подключён загрузчик сценария.
            },
            0.8f
        );

        loading->start();
    }
}

// ======================================================
// ГЛАВНАЯ ФУНКЦИЯ
// ======================================================

int main()
{
    // --------------------------------------------------
    // Инициализация настроек
    // --------------------------------------------------

    GameConfig config = loadGameConfig();

    bool fullscreen = config.fullscreen;

    // --------------------------------------------------
    // Инициализация локализации
    // --------------------------------------------------

    LanguageManager languageManager;

    const std::filesystem::path assetsRoot =
        std::filesystem::path(assetsPath(""));

    if (!languageManager.load(
        LanguageManager::Language::Russian,
        assetsRoot
    ))
    {
        std::cerr
            << "main: не удалось загрузить русский файл локализации: "
            << (assetsRoot / "Oskolki/Localization/ru.lang").string()
            << '\n';

        return 1;
    }

    // --------------------------------------------------
    // Инициализация ресурсов
    // --------------------------------------------------

    sf::Font font;

    if (!loadGameFont(font))
    {
        std::cerr
            << "main: не удалось загрузить игровой шрифт.\n";

        return 1;
    }

    sf::RenderWindow window = makeWindow(fullscreen);

    // --------------------------------------------------
    // Видеозаставка
    // --------------------------------------------------

    IntroVideo introVideo;

    const std::filesystem::path introPath =
        findFile("anim logo.mp4");

    Screen screen = Screen::Menu;

    float introTransitionElapsed = 0.f;

    if (introVideo.load(introPath.string()))
    {
        introVideo.start();
        screen = Screen::Intro;
    }
    else
    {
        std::cerr
            << "main: не удалось загрузить видеозаставку: "
            << introPath.string()
            << '\n';
    }

    // --------------------------------------------------
    // Затемняющий слой
    // --------------------------------------------------

    sf::RectangleShape transitionOverlay({
        static_cast<float>(WINDOW_WIDTH),
        static_cast<float>(WINDOW_HEIGHT)
    });

    transitionOverlay.setPosition({ 0.f, 0.f });
    transitionOverlay.setFillColor(sf::Color::Black);

    // --------------------------------------------------
    // Игровые экраны
    // --------------------------------------------------

    MainMenu menu(font);

    PauseMenu pauseMenu(font);

    Cinematic cinematic(font);

    ChapterScreen chapter(font);

    std::optional<LoadingScreen> loading;

    Screen settingsReturnScreen = Screen::Menu;

    // --------------------------------------------------
    // Локализация меню
    // --------------------------------------------------

    auto refreshMenuTexts = [&]()
    {
        menu.setLabels(
            languageManager.get("menu.continue"),
            languageManager.get("menu.new_game"),
            languageManager.get("menu.load_game"),
            languageManager.get("menu.settings"),
            languageManager.get("menu.exit")
        );

        pauseMenu.setLabels(
            languageManager.get("pause.resume"),
            languageManager.get("pause.settings"),
            languageManager.get("pause.main_menu")
        );
    };

    // --------------------------------------------------
    // Экран настроек
    // --------------------------------------------------

    sf::Text titleText(font, "", 42);
    sf::Text languageText(font, "", 30);
    sf::Text languageValueText(font, "", 30);
    sf::Text fsText(font, "", 30);
    sf::Text stateText(font, "", 30);
    sf::Text backText(font, "", 30);

    titleText.setFillColor(sf::Color(230, 225, 160));
    languageText.setFillColor(sf::Color(230, 225, 160));
    languageValueText.setFillColor(sf::Color(200, 220, 245));
    fsText.setFillColor(sf::Color(230, 225, 160));
    stateText.setFillColor(sf::Color(230, 225, 160));
    backText.setFillColor(sf::Color(200, 200, 200));

    titleText.setPosition({ 560.f, 100.f });
    languageText.setPosition({ 360.f, 250.f });
    languageValueText.setPosition({ 690.f, 250.f });
    fsText.setPosition({ 360.f, 330.f });
    stateText.setPosition({ 690.f, 330.f });
    backText.setPosition({ 560.f, 450.f });

    auto refreshSettingsTexts = [&]()
    {
        titleText.setString(
            languageManager.get("settings.title")
        );

        languageText.setString(
            languageManager.get("settings.language")
        );

        languageValueText.setString(
            wide(
                languageManager.getLanguage()
                    == LanguageManager::Language::Russian
                ? L"Русский"
                : L"English"
            )
        );

        fsText.setString(
            languageManager.get("settings.fullscreen")
        );

        stateText.setString(
            languageManager.get(
                fullscreen ? "settings.on" : "settings.off"
            )
        );

        backText.setString(
            languageManager.get("settings.back")
        );

        refreshMenuTexts();
    };

    refreshSettingsTexts();

    // --------------------------------------------------
    // Временный игровой экран
    // --------------------------------------------------

    sf::Text gameplayText(
        font,
        wide(L"Глава 1. Продолжение следует…"),
        28
    );

    gameplayText.setFillColor(sf::Color(220, 215, 200));
    gameplayText.setPosition({ 500.f, 340.f });

    sf::Text gameplayHint(
        font,
        wide(L"Esc — пауза"),
        20
    );

    gameplayHint.setFillColor(sf::Color(150, 150, 160));
    gameplayHint.setPosition({ 1100.f, 688.f });

    // --------------------------------------------------
    // Состояние сообщений об ошибках загрузки
    // --------------------------------------------------

    bool loadingErrorReported = false;

    // --------------------------------------------------
    // Главный цикл
    // --------------------------------------------------

    sf::Clock frameClock;

    while (window.isOpen())
    {
        const float dt = std::min(
            frameClock.restart().asSeconds(),
            MAX_DELTA_TIME
        );

        // ==================================================
        // ОБРАБОТКА СОБЫТИЙ
        // ==================================================

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
                continue;
            }

            // Изменение размера окна.

            if (const auto* resized =
                event->getIf<sf::Event::Resized>())
            {
                window.setView(makeGameView(resized->size));
            }

            // ----------------------------------------------
            // Клавиатура
            // ----------------------------------------------

            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>())
            {
                if (key->scancode == sf::Keyboard::Scan::Escape)
                {
                    switch (screen)
                    {
                        case Screen::Intro:
                            introVideo.skip();

                            introTransitionElapsed = 0.f;
                            screen = Screen::IntroTransition;
                            break;

                        case Screen::Gameplay:
                            screen = Screen::Pause;
                            break;

                        case Screen::Pause:
                            screen = Screen::Gameplay;
                            break;

                        case Screen::Settings:
                            screen = settingsReturnScreen;
                            break;

                        case Screen::Cinematic:
                            cinematic.skip();
                            chapter.start();
                            screen = Screen::Chapter;
                            break;

                        case Screen::Loading:
                            if (loading && loading->failed())
                            {
                                loading.reset();
                                loadingErrorReported = false;
                                screen = Screen::Menu;
                            }
                            break;

                        case Screen::IntroTransition:
                        case Screen::Chapter:
                        case Screen::Menu:
                            break;
                    }
                }
                else if (
                    key->scancode == sf::Keyboard::Scan::Space
                    && screen == Screen::Cinematic
                )
                {
                    cinematic.nextFrame();

                    if (cinematic.finished())
                    {
                        chapter.start();
                        screen = Screen::Chapter;
                    }
                }
            }

            // ----------------------------------------------
            // Левая кнопка мыши
            // ----------------------------------------------

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button != sf::Mouse::Button::Left)
                {
                    continue;
                }

                const sf::Vector2f mousePosition =
                    window.mapPixelToCoords(mouse->position);

                // Главное меню.

                if (screen == Screen::Menu)
                {
                    switch (menu.buttonAt(mousePosition))
                    {
                        case MainMenu::Button::Exit:
                            window.close();
                            break;

                        case MainMenu::Button::Settings:
                            settingsReturnScreen = Screen::Menu;
                            screen = Screen::Settings;
                            break;

                        case MainMenu::Button::NewGame:
                        case MainMenu::Button::Continue:
                            startLoading(
                                loading,
                                font,
                                cinematic
                            );

                            loadingErrorReported = false;
                            screen = Screen::Loading;
                            break;

                        case MainMenu::Button::Load:
                            std::cerr
                                << "main: загрузка сохранений "
                                << "пока не реализована.\n";
                            break;

                        default:
                            break;
                    }
                }

                // Пауза.

                else if (screen == Screen::Pause)
                {
                    switch (pauseMenu.buttonAt(mousePosition))
                    {
                        case PauseMenu::Button::Resume:
                            screen = Screen::Gameplay;
                            break;

                        case PauseMenu::Button::Settings:
                            settingsReturnScreen = Screen::Pause;
                            screen = Screen::Settings;
                            break;

                        case PauseMenu::Button::MainMenu:
                            screen = Screen::Menu;
                            break;

                        case PauseMenu::Button::None:
                        default:
                            break;
                    }
                }

                // Настройки.

                else if (screen == Screen::Settings)
                {
                    if (
                        languageText.getGlobalBounds().contains(mousePosition)
                        ||
                        languageValueText.getGlobalBounds().contains(mousePosition)
                    )
                    {
                        const auto nextLanguage =
                            languageManager.getLanguage()
                                == LanguageManager::Language::Russian
                            ? LanguageManager::Language::English
                            : LanguageManager::Language::Russian;

                        if (!languageManager.setLanguage(nextLanguage))
                        {
                            std::cerr
                                << "main: не удалось переключить язык\n";
                        }
                        else
                        {
                            refreshSettingsTexts();
                        }
                    }
                    else if (
                        fsText.getGlobalBounds().contains(mousePosition)
                        || stateText.getGlobalBounds().contains(mousePosition)
                    )
                    {
                        fullscreen = !fullscreen;
                        config.fullscreen = fullscreen;

                        if (!saveGameConfig(config))
                        {
                            std::cerr
                                << "main: настройки не сохранены.\n";
                        }

                        refreshSettingsTexts();

                        window = makeWindow(fullscreen);
                    }
                    else if (
                        backText.getGlobalBounds().contains(mousePosition)
                    )
                    {
                        screen = settingsReturnScreen;
                    }
                }
            }
        }

        if (!window.isOpen())
        {
            break;
        }

        // ==================================================
        // ОБНОВЛЕНИЕ
        // ==================================================

        switch (screen)
        {
            case Screen::Intro:
            {
                introVideo.update(dt);

                if (introVideo.finished())
                {
                    introTransitionElapsed = 0.f;
                    screen = Screen::IntroTransition;
                }

                break;
            }

            case Screen::IntroTransition:
            {
                introTransitionElapsed += dt;

                if (introTransitionElapsed >= INTRO_TRANSITION_DURATION)
                {
                    introTransitionElapsed =
                        INTRO_TRANSITION_DURATION;

                    screen = Screen::Menu;
                }

                break;
            }

            case Screen::Menu:
            {
                menu.update(mouseWorld(window));
                break;
            }

            case Screen::Loading:
            {
                if (loading)
                {
                    if (loading->update(dt))
                    {
                        loadingErrorReported = false;
                        cinematic.start();
                        screen = Screen::Cinematic;
                    }
                    else if (loading->failed())
                    {
                        if (!loadingErrorReported)
                        {
                            std::cerr
                                << "main: loading failed: "
                                << loading->errorMessage()
                                << '\n';

                            loadingErrorReported = true;
                        }
                    }
                }

                break;
            }

            case Screen::Cinematic:
            {
                cinematic.update(dt);

                if (cinematic.finished())
                {
                    chapter.start();
                    screen = Screen::Chapter;
                }

                break;
            }

            case Screen::Chapter:
            {
                chapter.update(dt);

                if (chapter.finished())
                {
                    screen = Screen::Gameplay;
                }

                break;
            }

            case Screen::Pause:
            {
                pauseMenu.update(mouseWorld(window));
                break;
            }

            case Screen::Gameplay:
            case Screen::Settings:
                break;
        }

        // ==================================================
        // ОТРИСОВКА
        // ==================================================

        window.clear(sf::Color::Black);

        switch (screen)
        {
            case Screen::Intro:
                introVideo.draw(window);
                break;

            case Screen::IntroTransition:
            {
                float alpha = 0.f;

                if (introTransitionElapsed < INTRO_FADE_OUT_DURATION)
                {
                    introVideo.draw(window);

                    const float progress =
                        introTransitionElapsed /
                        INTRO_FADE_OUT_DURATION;

                    alpha = std::clamp(progress, 0.f, 1.f);
                }
                else
                {
                    // ВАЖНО:
                    // Обновляем меню до его отрисовки.
                    // Это запускает анимацию логотипа и кнопок
                    // во время появления меню после видеозаставки.

                    menu.update(mouseWorld(window));
                    menu.draw(window);

                    const float fadeInElapsed =
                        introTransitionElapsed -
                        INTRO_FADE_OUT_DURATION;

                    const float progress =
                        fadeInElapsed /
                        MENU_FADE_IN_DURATION;

                    alpha = 1.f - std::clamp(
                        progress,
                        0.f,
                        1.f
                    );
                }

                transitionOverlay.setFillColor(
                    sf::Color(
                        0,
                        0,
                        0,
                        static_cast<std::uint8_t>(
                            std::clamp(alpha * 255.f, 0.f, 255.f)
                        )
                    )
                );

                window.draw(transitionOverlay);

                break;
            }

            case Screen::Menu:
                menu.draw(window);
                break;

            case Screen::Loading:
                if (loading)
                {
                    loading->draw(window);
                }
                break;

            case Screen::Cinematic:
                cinematic.draw(window);
                break;

            case Screen::Chapter:
                chapter.draw(window);
                break;

            case Screen::Gameplay:
                window.draw(gameplayText);
                window.draw(gameplayHint);
                break;

            case Screen::Pause:
                window.draw(gameplayText);
                window.draw(gameplayHint);
                pauseMenu.draw(window);
                break;

            case Screen::Settings:
                window.draw(titleText);
                window.draw(languageText);
                window.draw(languageValueText);
                window.draw(fsText);
                window.draw(stateText);
                window.draw(backText);
                break;
        }

        window.display();
    }

    return 0;
}
