#include <gtest/gtest.h>

#include "mandelbrot.hpp"

TEST(integration_test, render_pipeline) {
    // clang-format off
    auto state = AppState{
        .need_rerender = false
    };
    auto settings = RenderSettings{
        .width = 32, 
        .height = 32, 
        .max_iterations = 50
    };
    auto renderer = MandelbrotRenderer{2};
    // clang-format on

    auto pipeline = CalculateMandelbrotAsyncSender{state, settings, renderer};
    auto [matrix] = stdexec::sync_wait(std::move(pipeline)).value();

    EXPECT_TRUE(matrix.color_data.empty());
}
