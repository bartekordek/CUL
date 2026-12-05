#pragma once

#include "CUL/CUL.hpp"
#include "CUL/STL_IMPORTS/STD_cstdint.hpp"

namespace CUL::GUTILS
{
CULLib_API void dotProduct( const float* v1, const float* v2, int count, float* vout );
CULLib_API void sum( const float* v1, const float* v2, int count, float* vout );

CULLib_API void mandelbrot(
    float x0,
    float y0,
    float x1,
    float y1,
    std::int32_t width,
    std::int32_t height,
    std::int32_t maxIterations,
    std::int32_t* output );

CULLib_API void mandelbrotScalar(
    float x0,
    float y0,
    float x1,
    float y1,
    std::int32_t width,
    std::int32_t height,
    std::int32_t maxIterations,
    std::int32_t* output );
}  // namespace CUL::GUTILS
