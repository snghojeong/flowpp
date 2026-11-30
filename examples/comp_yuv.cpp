#include <cstdlib>
#include <exception>
#include <iostream>
#include <flowpp/flowpp.hpp>

int main() {
    constexpr int width  = 640;
    constexpr int height = 360;
    constexpr int fps    = 30;

    try {
        flowpp::graph pipeline;

        auto source = pipeline.get<flowpp::yuv_source>(
            "input.yuv", width, height
        );

        auto encoder = pipeline.get<flowpp::mpeg4_encoder>(
            width, height, fps
        );

        auto writer = pipeline.get<flowpp::file_writer>(
            "output.mp4"
        );

        source | encoder | writer;

        const auto result = pipeline.run(5000, fps);

        std::cout << "Pipeline execution finished with status: "
                  << result << '\n';

        return result == 0 ? EXIT_SUCCESS : EXIT_FAILURE;

    } catch (const std::exception& e) {
        std::cerr << "Runtime error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
