cmake_minimum_required(VERSION 3.10)
project(SubwaySurfers)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SFML_DIR "C:/msys64/mingw64/lib/cmake/SFML")
find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)
set(SOURCES
    main.cpp
    Coin.cpp
    TrackManager.cpp
    ScoreManager.cpp
    PowerUp.cpp
    Obstacle.cpp
    Player.cpp
    GameEngine.cpp
    Button.cpp
    UIUtils.cpp
)
add_executable(subwaysurfers ${SOURCES})
target_link_libraries(subwaysurfers sfml-graphics sfml-window sfml-system sfml-audio)
file(GLOB RESOURCES "${CMAKE_SOURCE_DIR}/asset/*.png" "${CMAKE_SOURCE_DIR}/*.TTF" "${CMAKE_SOURCE_DIR}/asset/*.wav" "${CMAKE_SOURCE_DIR}/asset/*.jpg")
file(COPY ${RESOURCES} DESTINATION ${CMAKE_BINARY_DIR})
file(GLOB_RECURSE FONT_FILES "${CMAKE_SOURCE_DIR}/lilita-one/*.ttf")
file(COPY ${FONT_FILES} DESTINATION ${CMAKE_BINARY_DIR})
# sudo apt install libsfml-dev
