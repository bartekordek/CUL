#include "MathTest.hpp"
#include "CUL/GenericUtils/SIMD.hpp"
#include "CUL/STL_IMPORTS/STD_algorithm.hpp"
#include "CUL/STL_IMPORTS/STD_chrono.hpp"
#include "CUL/STL_IMPORTS/STD_cmath.hpp"
#include "CUL/STL_IMPORTS/STD_cstdint.hpp"
#include "CUL/STL_IMPORTS/STD_iostream.hpp"
#include "CUL/STL_IMPORTS/STD_vector.hpp"

MathTests::MathTests()
{
}

constexpr std::size_t g_dataSize{ 1234567u };

TEST_F( MathTests, SUM_ISPC )
{
    std::vector<float> one( g_dataSize, 1.f );
    std::vector<float> two( g_dataSize, 2.f );
    std::vector<float> result( g_dataSize, 0.f );

    CUL::GUTILS::sum( one.data(), two.data(), static_cast<int>( g_dataSize ),
                      result.data() );
}

TEST_F( MathTests, SUM_NORMAL )
{
    std::vector<float> one( g_dataSize, 1.f );
    std::vector<float> two( g_dataSize, 2.f );
    std::vector<float> result( g_dataSize, 0.f );

    for( std::size_t i = 0u; i < g_dataSize; ++i )
    {
        result[i] = one[i] + two[i];
    }
}

TEST_F( MathTests, MANDELBROT_ISPC_VS_SCALAR )
{
    constexpr std::int32_t width = 768;
    constexpr std::int32_t height = 512;
    constexpr std::int32_t maxIterations = 256;
    constexpr std::int32_t repeats = 4;
    constexpr float x0 = -2.0f;
    constexpr float y0 = -1.0f;
    constexpr float x1 = 1.0f;
    constexpr float y1 = 1.0f;

    const std::size_t pixelCount =
        static_cast<std::size_t>( width ) * static_cast<std::size_t>( height );
    std::vector<std::int32_t> scalarOutput( pixelCount, 0 );
    std::vector<std::int32_t> ispcOutput( pixelCount, 0 );

    // Warm-up (excluded from timing).
    CUL::GUTILS::mandelbrotScalar( x0, y0, x1, y1, width, height, maxIterations,
                                   scalarOutput.data() );
    CUL::GUTILS::mandelbrot( x0, y0, x1, y1, width, height, maxIterations,
                             ispcOutput.data() );

    using Clock = std::chrono::steady_clock;

    const auto scalarStart = Clock::now();
    for( std::int32_t r = 0; r < repeats; ++r )
    {
        CUL::GUTILS::mandelbrotScalar( x0, y0, x1, y1, width, height, maxIterations,
                                       scalarOutput.data() );
    }
    const auto scalarEnd = Clock::now();

    const auto ispcStart = Clock::now();
    for( std::int32_t r = 0; r < repeats; ++r )
    {
        CUL::GUTILS::mandelbrot( x0, y0, x1, y1, width, height, maxIterations,
                                 ispcOutput.data() );
    }
    const auto ispcEnd = Clock::now();

    const auto scalarMs =
        std::chrono::duration<double, std::milli>( scalarEnd - scalarStart ).count();
    const auto ispcMs =
        std::chrono::duration<double, std::milli>( ispcEnd - ispcStart ).count();
    const double speedup = scalarMs / ispcMs;

    std::cout << "[Mandelbrot] " << width << "x" << height
              << ", maxIter=" << maxIterations << ", repeats=" << repeats << '\n';
    std::cout << "  scalar: " << scalarMs << " ms\n";
    std::cout << "  ispc:   " << ispcMs << " ms\n";
    std::cout << "  speedup:" << speedup << "x\n";

    // Escape-count boundaries can differ by 1 due to SIMD vs scalar float
    // evaluation (FMA / rounding). Exact equality is not guaranteed.
    std::int32_t mismatches = 0;
    std::int32_t maxDiff = 0;
    for( std::size_t i = 0; i < pixelCount; ++i )
    {
        const std::int32_t diff = std::abs( scalarOutput[i] - ispcOutput[i] );
        maxDiff = std::max( maxDiff, diff );
        if( diff != 0 )
        {
            ++mismatches;
        }
    }

    std::cout << "  mismatches (<=1 ok): " << mismatches << ", maxDiff=" << maxDiff
              << '\n';
    EXPECT_LE( maxDiff, 1 );
    EXPECT_LT( mismatches, static_cast<std::int32_t>( pixelCount / 100 ) );

    // Compute-bound SIMD should beat scalar by a healthy margin on AVX2.
    EXPECT_GT( speedup, 2.0 );
}

TEST_F( MathTests, ISPC_SphereIntersectionCorrectness )
{
}