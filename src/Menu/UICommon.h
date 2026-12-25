#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

#include <SFML/Graphics.hpp>

namespace fs = std::filesystem;

namespace UICommon
{
    inline fs::path executableDirectory()
    {
        std::vector<wchar_t> buffer(512);

        while (true)
        {
            const DWORD length = GetModuleFileNameW(
                nullptr,
                buffer.data(),
                static_cast<DWORD>(buffer.size())
            );

            if (length == 0)
                return {};

            if (length < buffer.size() - 1)
            {
                return fs::path(
                    std::wstring(buffer.data(), length)
                ).parent_path();
            }

            if (buffer.size() >= 32768)
                return {};

            buffer.resize(buffer.size() * 2);
        }
    }

    inline bool directoryExists(const fs::path& path)
    {
        std::error_code error;
        return fs::is_directory(path, error) && !error;
    }

    inline bool fileExists(const fs::path& path)
    {
        std::error_code error;
        return fs::is_regular_file(path, error) && !error;
    }

    inline bool isGameAssetsDirectory(const fs::path& path)
    {
        return directoryExists(path)
            && fileExists(
                path / "Oskolki/MainMenu/Buttons/button_frame.png"
            )
            && fileExists(
                path / "Oskolki/Localization/ru.lang"
            );
    }
}

inline fs::path findAssetsDir()
{
    static const fs::path cachedPath = []
    {
        std::error_code error;

        // 1. Проверяем рабочую директорию.
        const fs::path workingDirectory =
            fs::current_path(error);

        if (!error)
        {
            const fs::path candidate =
                workingDirectory / "assets";

            if (UICommon::isGameAssetsDirectory(candidate))
            {
                const fs::path result =
                    fs::absolute(candidate, error);

                const fs::path finalPath =
                    error ? candidate : result;

                std::cout
                    << "UICommon: assets directory found: "
                    << finalPath.string()
                    << '\n';

                return finalPath;
            }
        }

        // 2. Ищем рядом с exe и в родительских каталогах.
        fs::path current =
            UICommon::executableDirectory();

        for (int level = 0; level < 5; ++level)
        {
            if (current.empty())
                break;

            const fs::path candidate =
                current / "assets";

            if (UICommon::isGameAssetsDirectory(candidate))
            {
                std::cout
                    << "UICommon: assets directory found: "
                    << candidate.string()
                    << '\n';

                return candidate;
            }

            const fs::path parent =
                current.parent_path();

            if (parent.empty() || parent == current)
                break;

            current = parent;
        }

        std::cerr
            << "UICommon: game assets directory not found\n";

        return fs::path("assets");
    }();

    return cachedPath;
}

inline std::string assetsPath(const std::string& relativePath)
{
    return (
        findAssetsDir() / fs::path(relativePath)
    ).string();
}

inline std::string texturePath(const std::string& name)
{
    return assetsPath("Oskolki/Textures/" + name);
}

inline sf::String wide(const wchar_t* text)
{
    if (text == nullptr)
        return {};

    return sf::String(text);
}

inline bool loadTexture(
    const std::string& relativePath,
    sf::Texture& texture
)
{
    if (relativePath.empty())
    {
        std::cerr
            << "UICommon: cannot load texture: empty relative path\n";

        return false;
    }

    const std::string fullPath =
        assetsPath(relativePath);

    if (!texture.loadFromFile(fullPath))
    {
        std::cerr
            << "UICommon: texture loading failed: "
            << fullPath
            << '\n';

        return false;
    }

    const sf::Vector2u size =
        texture.getSize();

    if (size.x == 0 || size.y == 0)
    {
        std::cerr
            << "UICommon: texture has invalid dimensions: "
            << fullPath
            << '\n';

        return false;
    }

    return true;
}

inline bool loadGameFont(sf::Font& font)
{
    constexpr const char* SYSTEM_ARIAL =
        "C:/Windows/Fonts/arial.ttf";

    if (font.openFromFile(SYSTEM_ARIAL))
        return true;

    std::cerr
        << "UICommon: Arial not found, trying assets fonts\n";

    const char* assetFonts[] =
    {
        "Oskolki/Fonts/font.ttf",
        "fonts/font.ttf"
    };

    for (const char* relativePath : assetFonts)
    {
        const std::string fullPath =
            assetsPath(relativePath);

        if (font.openFromFile(fullPath))
            return true;

        std::cerr
            << "UICommon: font not found: "
            << fullPath
            << '\n';
    }

    // 3. Резервные системные шрифты.
    // Загружаем их непосредственно в переданный объект font.
    constexpr const char* FALLBACK_FONTS[] =
    {
        "C:/Windows/Fonts/tahoma.ttf",
        "C:/Windows/Fonts/segoeui.ttf"
    };

    for (const char* path : FALLBACK_FONTS)
    {
        if (font.openFromFile(path))
        {
            std::cerr
                << "UICommon: fallback font loaded: "
                << path
                << '\n';

            return true;
        }
    }

    std::cerr
        << "UICommon: no available font found\n";

    return false;
}

inline sf::Text makeText(
    const sf::Font& font,
    const std::string& text,
    unsigned int characterSize,
    sf::Vector2f position,
    sf::Color color
)
{
    sf::Text result(font, text, characterSize);

    result.setFillColor(color);
    result.setPosition(position);

    return result;
}