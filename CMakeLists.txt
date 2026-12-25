cmake_minimum_required(VERSION 3.28)

project(OskolkiBarera LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# --------------------------------------------------
# C++17
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# SFML 3.1
# --------------------------------------------------

set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_EXAMPLES OFF)
set(SFML_BUILD_TEST_SUITE OFF)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/SFML-3.1.0/CMakeLists.txt")
    message(STATUS "Using local SFML source: SFML-3.1.0")
    add_subdirectory(SFML-3.1.0)
else()
    message(STATUS "Local SFML source not found. Searching installed SFML 3.1...")
    find_package(SFML 3.1 CONFIG REQUIRED COMPONENTS Graphics Audio)
endif()

# --------------------------------------------------
# FFmpeg
# --------------------------------------------------

set(FFMPEG_ROOT "C:/ffmpeg" CACHE PATH "FFmpeg installation directory")

find_path(FFMPEG_INCLUDE_DIR
    NAMES libavformat/avformat.h
    PATHS "${FFMPEG_ROOT}/include"
    REQUIRED
)

find_library(AVFORMAT_LIBRARY
    NAMES avformat
    PATHS "${FFMPEG_ROOT}/lib"
    REQUIRED
)

find_library(AVCODEC_LIBRARY
    NAMES avcodec
    PATHS "${FFMPEG_ROOT}/lib"
    REQUIRED
)

find_library(AVUTIL_LIBRARY
    NAMES avutil
    PATHS "${FFMPEG_ROOT}/lib"
    REQUIRED
)

find_library(SWSCALE_LIBRARY
    NAMES swscale
    PATHS "${FFMPEG_ROOT}/lib"
    REQUIRED
)

find_library(SWRESAMPLE_LIBRARY
    NAMES swresample
    PATHS "${FFMPEG_ROOT}/lib"
    REQUIRED
)

# --------------------------------------------------
# Игра
# --------------------------------------------------

add_executable(OskolkiBarera
    src/main.cpp

    src/Localization/LanguageManager.cpp

    src/Menu/MainMenu.cpp
    src/Menu/MenuButton.cpp
    src/Menu/PauseMenu.cpp
    src/Menu/SettingsMenu.cpp

    src/Menu/IntroVideo.cpp
)

target_compile_features(OskolkiBarera PRIVATE cxx_std_17)

target_compile_definitions(OskolkiBarera PRIVATE
    SFML_STATIC
)

target_include_directories(OskolkiBarera PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${FFMPEG_INCLUDE_DIR}"
)

target_link_libraries(OskolkiBarera PRIVATE
    SFML::Graphics
    SFML::Audio

    "${AVFORMAT_LIBRARY}"
    "${AVCODEC_LIBRARY}"
    "${AVUTIL_LIBRARY}"
    "${SWSCALE_LIBRARY}"
    "${SWRESAMPLE_LIBRARY}"
)

# --------------------------------------------------
# MinGW
# --------------------------------------------------

if(MINGW)
    target_link_options(OskolkiBarera PRIVATE
        -static
        -static-libgcc
        -static-libstdc++
    )
endif()

# --------------------------------------------------
# Рабочая директория для запуска из Visual Studio
# --------------------------------------------------

set_property(TARGET OskolkiBarera PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

# --------------------------------------------------
# Копирование DLL FFmpeg рядом с exe
# --------------------------------------------------

if(WIN32)
    file(GLOB FFMPEG_RUNTIME_DLLS
        "${FFMPEG_ROOT}/bin/*.dll"
    )

    if(FFMPEG_RUNTIME_DLLS)
        add_custom_command(TARGET OskolkiBarera POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${FFMPEG_RUNTIME_DLLS}
                "$<TARGET_FILE_DIR:OskolkiBarera>"
            COMMENT "Copying FFmpeg runtime DLLs"
        )
    else()
        message(WARNING
            "FFmpeg DLLs were not found in ${FFMPEG_ROOT}/bin. "
            "The application may require FFmpeg DLLs in PATH at runtime."
        )
    endif()
endif()