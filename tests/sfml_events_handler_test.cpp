#include <gtest/gtest.h>

#include "mandelbrot.hpp"
#include "sfml_events_handler.hpp"

using namespace std::chrono_literals;

TEST(sfml_events_handler_test, on_close) {
    auto window = sf::RenderWindow{sf::VideoMode({800, 600}), "Mandelbrot"};
    auto settings = RenderSettings{};
    auto state = AppState{.should_exit=true};
    auto clock = sf::Clock{};

    auto handler = SfmlEventHandler{window, settings, state, clock};

    {
        const auto expected = std::nullopt;
        const auto actual = stdexec::sync_wait(std::move(handler));
        EXPECT_EQ(actual, expected);
    }
}

TEST(sfml_events_handler_test, on_zoom) {
    auto window = sf::RenderWindow{sf::VideoMode({800, 600}), "Mandelbrot"};
    auto settings = RenderSettings{.width = 800, .height = 600};
    auto state = AppState{.left_mouse_pressed = true};
    auto clock = sf::Clock{};

    sf::Mouse::setPosition({400, 300}, window);
    std::this_thread::sleep_for(150ms);

    auto handler = SfmlEventHandler{window, settings, state, clock};
    stdexec::sync_wait(std::move(handler));

    EXPECT_TRUE(state.need_rerender);
    EXPECT_LT(state.viewport.width(), mandelbrot::ViewPort{}.width());
}