// Same algorithm as the official ISPC Mandelbrot example.
static inline int32 mandel( float c_re, float c_im, int32 count )
{
    float z_re = c_re;
    float z_im = c_im;
    int32 i;

    for( i = 0; i < count; ++i )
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

export void mandelbrot(
    uniform float x0,
    uniform float y0,
    uniform float x1,
    uniform float y1,
    uniform int32 width,
    uniform int32 height,
    uniform int32 maxIterations,
    uniform int32 output[] )
{
    const float dx = ( x1 - x0 ) / width;
    const float dy = ( y1 - y0 ) / height;

    foreach( j = 0 ... height, i = 0 ... width )
    {
        const float x = x0 + i * dx;
        const float y = y0 + j * dy;
        const int32 index = j * width + i;
        output[index] = mandel( x, y, maxIterations );
    }
}

export void dotProduct(
    uniform const float v1[],
    uniform const float v2[],
    uniform int count,
    uniform float vout[] )
{
    foreach( i = 0 ... count )
    {
        vout[i] += v1[i] * v2[i];
    }
}

export void sum(
    uniform const float v1[],
    uniform const float v2[],
    uniform int count,
    uniform float vout[] )
{
    foreach( i = 0 ... count )
    {
        vout[i] = v1[i] + v2[i];
    }
}
