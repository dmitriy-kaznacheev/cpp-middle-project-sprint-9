#include <gtest/gtest.h>

#include "mandelbrot.hpp"
#include "mandelbrot_sender.hpp"

TEST(mandelbrot_sender_test, num_iterations_for_pixels) {
    // clang-format off
    const auto viewport = mandelbrot::ViewPort {
        .x_min = -1.0, 
        .x_max = 1.0, 
        .y_min = -1.0, 
        .y_max = 1.0
    };
    const auto settings = RenderSettings {
        .width = 2, 
        .height = 2, 
        .max_iterations = 100, 
        .escape_radius = 2.0
    };
    const auto region = PixelRegion {
        .start_row = 0, 
        .end_row = 3, 
        .start_col = 0, 
        .end_col = 2
    };
    // clang-format on

    auto sender = MandelbrotSender{viewport, settings, region};
    auto [matrix] = stdexec::sync_wait(std::move(sender)).value();

    {
        const auto expected = region.end_row - region.start_row;
        const auto actual = matrix.size();
        ASSERT_EQ(actual, expected);
    }

    {
        const auto expected = region.end_col - region.start_col;
        const auto actual = matrix[0].size();
        ASSERT_EQ(actual, expected);
    }

    {
        const auto expected = settings.max_iterations;
        const auto actual = matrix[1][1];
        EXPECT_EQ(actual, expected);
    }
}