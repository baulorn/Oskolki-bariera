
#include "LanguageManager.h"

#include <fstream>
#include <string>
#include <utility>

namespace {

std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";

    const std::size_t first = value.find_first_not_of(whitespace);

    if (first == std::string::npos) {
        return {};
    }

    const std::size_t last = value.find_last_not_of(whitespace);

    return value.substr(first, last - first + 1);
}

std::u32string decodeUtf8(const std::string& text) {
    std::u32string result;
    result.reserve(text.size());

    std::size_t i = 0;

    while (i < text.size()) {
        const unsigned char first =
            static_cast<unsigned char>(text[i]);

        char32_t codePoint = 0;
        std::size_t length = 0;

        if (first <= 0x7F) {
            codePoint = first;
            length = 1;
        }
        else if ((first & 0xE0) == 0xC0) {
            codePoint = first & 0x1F;
            length = 2;
        }
        else if ((first & 0xF0) == 0xE0) {
            codePoint = first & 0x0F;
            length = 3;
        }
        else if ((first & 0xF8) == 0xF0) {
            codePoint = first & 0x07;
            length = 4;
        }
        else {
            result.push_back(U'\uFFFD');
            ++i;
            continue;
        }

        if (i + length > text.size()) {
            result.push_back(U'\uFFFD');
            break;
        }

        bool valid = true;

        for (std::size_t j = 1; j < length; ++j) {
            const unsigned char next =
                static_cast<unsigned char>(text[i + j]);

            if ((next & 0xC0) != 0x80) {
                valid = false;
                break;
            }

            codePoint = (codePoint << 6) | (next & 0x3F);
        }

        if (length == 2 && codePoint < 0x80) valid = false;
        if (length == 3 && codePoint < 0x800) valid = false;
        if (length == 4 && codePoint < 0x10000) valid = false;

        if (codePoint > 0x10FFFF ||
            (codePoint >= 0xD800 && codePoint <= 0xDFFF)) {
            valid = false;
        }

        if (valid) {
            result.push_back(codePoint);
            i += length;
        }
        else {
            result.push_back(U'\uFFFD');
            ++i;
        }
    }

    return result;
}

} // namespace

std::filesystem::path LanguageManager::getLanguageFile(
    Language language,
    const std::filesystem::path& assetsPath
) const {
    const char* fileName =
        language == Language::Russian ? "ru.lang" : "en.lang";

    return assetsPath / "Oskolki" / "Localization" / fileName;
}

bool LanguageManager::load(
    Language language,
    const std::filesystem::path& assetsPath
) {
    const std::filesystem::path filePath =
        getLanguageFile(language, assetsPath);

    std::ifstream file(filePath, std::ios::binary);

    if (!file.is_open()) {
        return false;
    }

    std::unordered_map<std::string, sf::String> newTranslations;

    std::string line;

    while (std::getline(file, line)) {
        // Удаляем UTF-8 BOM в начале файла.
        if (newTranslations.empty() && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }

        line = trim(line);

        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }

        const std::size_t separator = line.find('=');

        if (separator == std::string::npos) {
            continue;
        }

        const std::string key = trim(line.substr(0, separator));
        const std::string value = trim(line.substr(separator + 1));

        if (key.empty()) {
            continue;
        }

        newTranslations[key] = sf::String(decodeUtf8(value));
    }

    if (file.bad() || newTranslations.empty()) {
        return false;
    }

    m_translations = std::move(newTranslations);
    m_currentLanguage = language;
    m_assetsPath = assetsPath;
    m_isLoaded = true;

    return true;
}

bool LanguageManager::setLanguage(Language language) {
    if (m_isLoaded && m_currentLanguage == language) {
        return true;
    }

    return load(language, m_assetsPath);
}

LanguageManager::Language LanguageManager::getLanguage() const {
    return m_currentLanguage;
}

sf::String LanguageManager::get(const std::string& key) const {
    const auto it = m_translations.find(key);

    if (it != m_translations.end()) {
        return it->second;
    }

    return sf::String(decodeUtf8(key));
}

bool LanguageManager::isLoaded() const {
    return m_isLoaded;
}
