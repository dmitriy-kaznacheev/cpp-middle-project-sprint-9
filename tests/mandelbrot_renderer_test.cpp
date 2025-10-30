#include <gtest/gtest.h>

#include "mandelbrot.hpp"
#include "mandelbrot_renderer.hpp"

namespace mandelbrot {
// helper
inline bool operator==(const RgbColor &lhs, const RgbColor &rhs) {
    return (lhs.r == rhs.r) && (lhs.g == rhs.g) && (lhs.b == rhs.b);
}
}

TEST(mandelbrot_renderer_test, render_async) {
    // clang-format off
    const auto viewport = mandelbrot::ViewPort{};
    const auto settings = RenderSettings{
        .width = 16, 
        .height = 16, 
        .max_iterations = 50
    };
    // clang-format on

    auto renderer = MandelbrotRenderer{4};
    auto sender = renderer.RenderAsync<4>(viewport, settings);
    auto [matrix] = stdexec::sync_wait(std::move(sender)).value();

    {
        const auto expected = settings.height;
        const auto actual = matrix.color_data.size();
        ASSERT_EQ(actual, expected);
    }

    {
        const auto expected = settings.width;
        const auto actual = matrix.color_data[0].size();
        ASSERT_EQ(actual, expected);
    }

    {
        const auto expected = settings.width;
        const auto actual = matrix.settings.width;
        EXPECT_EQ(actual, expected);
    }

    {
        const auto expected = viewport.x_min;
        const auto actual = matrix.viewport.x_min;
        EXPECT_EQ(actual, expected);
    }

    {
        const auto expected = viewport.y_min;
        const auto actual = matrix.viewport.y_min;
        EXPECT_EQ(actual, expected);
    }
    {
        const auto expected = viewport.x_max;
        const auto actual = matrix.viewport.x_max;
        EXPECT_EQ(actual, expected);
    }

    {
        const auto expected = viewport.y_max;
        const auto actual = matrix.viewport.y_max;
        EXPECT_EQ(actual, expected);
    }

    {
        const auto y_center = matrix.color_data.size() / 2;
        const auto x_center = matrix.color_data[0].size() / 2;
        
        const auto expected = mandelbrot::RgbColor{0, 0, 0};
        const auto actual = matrix.color_data[y_center][x_center];
        EXPECT_EQ(actual, expected);
    }
}