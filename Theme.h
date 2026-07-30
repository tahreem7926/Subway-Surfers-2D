#ifndef THEME_H
#define THEME_H

#include <SFML/Graphics.hpp>

namespace Theme {
    // Backgrounds
    inline const sf::Color BG_DARK(13, 2, 33);
    inline const sf::Color PANEL_BG(20, 20, 45, 220);

    // Accents
    inline const sf::Color ACCENT_DANGER(255, 46, 99);
    inline const sf::Color ACCENT_POSITIVE(0, 245, 212);

    // Text
    inline const sf::Color TEXT_PRIMARY(245, 245, 245);
    inline const sf::Color TEXT_MUTED(160, 160, 175);

    // Layout
    constexpr float MARGIN = 20.f;
    constexpr float PANEL_PADDING = 15.f;
    constexpr unsigned FONT_SIZE_LARGE = 54;
    constexpr unsigned FONT_SIZE_MEDIUM = 32;
    constexpr unsigned FONT_SIZE_SMALL = 18;

    // HUD panel (score/coins box)
    constexpr float HUD_WIDTH = 250.f;
    constexpr float HUD_HEIGHT = 90.f;
    constexpr float HUD_X = MARGIN;
    constexpr float HUD_Y = MARGIN;

    // FIXED: Game constants to eliminate magic numbers
    constexpr float LANE_WIDTH = 400.0f;
    constexpr float WINDOW_WIDTH = 1200.0f;
    constexpr float WINDOW_HEIGHT = 800.0f;
    constexpr float PLAYER_Y_POSITION = 700.0f;
    constexpr float SLIDE_OFFSET_Y = 30.0f;

    // Power-up durations (in seconds)
    constexpr float MAGNET_DURATION = 6.0f;
    constexpr float JETPACK_DURATION = 15.0f;
    constexpr float SHIELD_DURATION = 25.0f;
    constexpr float DOUBLE_COIN_DURATION = 12.0f;
    constexpr float SCORE_BOOSTER_DURATION = 10.0f;

    // Spawn rates
    constexpr float OBSTACLE_SPAWN_RATE = 2.0f;
    constexpr float COIN_SPAWN_RATE = 0.5f;
    constexpr float POWER_UP_SPAWN_RATE = 3.0f;

    // Spawn weights (percentages)
    constexpr int MAGNET_SPAWN_WEIGHT = 30;
    constexpr int DOUBLE_COIN_SPAWN_WEIGHT = 25;
    constexpr int JETPACK_SPAWN_WEIGHT = 18;
    constexpr int SCORE_BOOST_SPAWN_WEIGHT = 15;
    constexpr int SHIELD_SPAWN_WEIGHT = 12;

    // Magnet pull speed
    constexpr float MAGNET_PULL_SPEED = 800.0f;

    // Pause overlay alpha
    constexpr int PAUSE_OVERLAY_ALPHA = 150;
}

#endif