
#pragma once

#include <SFML/System/String.hpp>

#include <filesystem>
#include <string>
#include <unordered_map>

class LanguageManager {
public:
    enum class Language {
        Russian,
        English
    };

    LanguageManager() = default;

    bool load(Language language, const std::filesystem::path& assetsPath);

    bool setLanguage(Language language);

    Language getLanguage() const;

    sf::String get(const std::string& key) const;

    bool isLoaded() const;

private:
    Language m_currentLanguage = Language::Russian;

    std::unordered_map<std::string, sf::String> m_translations;

    std::filesystem::path m_assetsPath;

    bool m_isLoaded = false;

    std::filesystem::path getLanguageFile(
        Language language,
        const std::filesystem::path& assetsPath
    ) const;
};
