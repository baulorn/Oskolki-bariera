# Осколки барьера

Сборка (MinGW):

    cd OskolkiBarera
    mkdir build
    cd build
    cmake .. -G "MinGW Makefiles"
    mingw32-make -j4

Запуск: build\bin\OskolkiBarera.exe

Требования:
- папка SFML-3.1.0 рядом с CMakeLists.txt
- шрифт: assets/Oskolki/Fonts/font.ttf
