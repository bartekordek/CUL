#include "CUL/GenericUtils/SIMD.hpp"

namespace ispc
{
extern "C"
{
    extern void dotProduct( const float v1[], const float v2[], int count, float vout[] );
    extern void sum( const float* v1, const float* v2, int count, float* vout );
    extern void mandelbrot(
        float x0,
        float y0,
        float x1,
        float y1,
        std::int32_t width,
        std::int32_t height,
        std::int32_t maxIterations,
        std::int32_t output[] );
}
}  // namespace ispc

namespace
{
std::int32_t mandelScalar( float c_re, float c_im, std::int32_t maxIterations )
{
    float z_re = c_re;
    float z_im = c_im;
    std::int32_t i = 0;

    for( ; i < maxIterations; ++i )
    {
        if( z_re * z_re + z_im * z_im > 4.0f )
        {
            break;
        }

        const float new_re = z_re * z_re - z_im * z_im;
        const float new_im = 2.0f * z_re * z_im;
        z_re = c_re + new_re;
        z_im = c_im + new_im;
    }

    return i;
}
}  // namespace

namespace CUL::GUTILS
{
void dotProduct( const float v1[], const float v2[], int count, float vout[] )
{
    ispc::dotProduct( v1, v2, count, vout );
}

void sum( const float v1[], const float v2[], int count, float vout[] )
{
    ispc::sum( v1, v2, count, vout );
}

void mandelbrot(
    float x0,
    float y0,
    float x1,
    float y1,
    std::int32_t width,
    std::int32_t height,
    std::int32_t maxIterations,
    std::int32_t* output )
{
    ispc::mandelbrot( x0, y0, x1, y1, width, height, maxIterations, output );
}

void mandelbrotScalar(
    float x0,
    float y0,
    float x1,
    float y1,
    std::int32_t width,
    std::int32_t height,
    std::int32_t maxIterations,
    std::int32_t* output )
{
    const float dx = ( x1 - x0 ) / static_cast<float>( width );
    const float dy = ( y1 - y0 ) / static_cast<float>( height );

    for( std::int32_t j = 0; j < height; ++j )
    {
        for( std::int32_t i = 0; i < width; ++i )
        {
            const float x = x0 + static_cast<float>( i ) * dx;
            const float y = y0 + static_cast<float>( j ) * dy;
            output[j * width + i] = mandelScalar( x, y, maxIterations );
        }
    }
}
}  // namespace CUL::GUTILS
