cmake_minimum_required(VERSION 3.16)
project(AntiAirDefense LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Поиск SFML 3 ---
# Требуется установленный SFML 3.x. Компоненты в SFML 3:
# Graphics, Window, System, Audio.
# find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

# Если find_package не находит SFML, можно подключить через FetchContent
# (раскомментируйте блок ниже и закомментируйте find_package выше):
#
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0)
FetchContent_MakeAvailable(SFML)

# --- Исходники ---
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/ResourceManager.cpp
    src/AudioManager.cpp
    src/Aircraft.cpp
    src/Projectile.cpp
    src/Cannon.cpp
    src/Bonus.cpp
    src/Button.cpp
    src/SpawnManager.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_options(${PROJECT_NAME} PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)

# В SFML 3 цели именуются SFML::Graphics, SFML::Audio и т.д.
target_link_libraries(${PROJECT_NAME} PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

# Копируем папку assets рядом с исполняемым файлом, чтобы относительные
# пути к ресурсам работали при запуске из каталога сборки.
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)
