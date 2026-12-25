#include "dansandu/chocolate/geometry/sphere.hpp"
#include "dansandu/ballotin/file_system.hpp"
#include "dansandu/canvas/color.hpp"
#include "dansandu/canvas/gif.hpp"
#include "dansandu/canvas/image.hpp"
#include "dansandu/chocolate/raster/drawing.hpp"
#include "dansandu/chocolate/transformation.hpp"
#include "dansandu/math/common.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::ballotin::file_system::readBinaryFile;
using dansandu::ballotin::file_system::writeBinaryFile;
using dansandu::canvas::color::Color;
using dansandu::canvas::gif::getGifBinary;
using dansandu::canvas::image::Image;
using dansandu::chocolate::transposed;
using dansandu::chocolate::geometry::sphere::generateSphere;
using dansandu::chocolate::raster::drawing::drawWireframe;
using dansandu::math::pi;

using namespace dansandu::chocolate::transformation;

TEST_CASE("sphere")
{
    auto images = std::vector<Image>{};

    const auto meshResolution = 10;

    const auto [vertices, triangles] = generateSphere(150.0, meshResolution, meshResolution);
    const auto width = 200;
    const auto height = 200;
    // The rotation must not place a meridian exactly on the horizontal center of the image. The viewport maps the
    // center to 99.5, so rounding it to a pixel would depend on the platform's math library. With a mesh resolution
    // of 10 and a speed of 2, this happens only if the frame count is divisible by four.
    const auto frameCount = 99;
    const auto symmetryRadians = 2.0 * pi<double> / meshResolution;
    const auto speed = 2.0;

    for (auto i = 0; i < frameCount; ++i)
    {
        const auto rotation = speed * symmetryRadians * i / frameCount;
        const auto transformation =
            transposed(perspective(1.0, 2000.0, 1.92, 1.0) * translate(0.0, 0.0, -200.0) * rotateByY(rotation));

        auto tVertices = vertices * transformation;
        tVertices = dehomogenized(tVertices) * transposed(viewport(width, height));

        auto frame = Image{width, height};
        drawWireframe(tVertices, triangles, Color::magenta, frame);
        images.push_back(std::move(frame));
    }

    auto frames = std::vector<const Image*>{};
    for (const auto& image : images)
    {
        frames.push_back(&image);
    }

    const auto delayCentiseconds = 3;
    const auto actual = getGifBinary(frames, delayCentiseconds);

    auto sphereMatchesGif = (actual == readBinaryFile("resources/test/dansandu/chocolate/expected_sphere.gif"));
    if (!sphereMatchesGif)
    {
        writeBinaryFile("target/temporary/actual_sphere.gif", actual);
    }

    REQUIRE(sphereMatchesGif);
}
