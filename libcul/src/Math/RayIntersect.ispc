typedef float<3> float3;

static inline float dot3( float3 a, float3 b )
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline float3 load3( uniform const float v[], int i )
{
    float3 r = { v[3 * i + 0], v[3 * i + 1], v[3 * i + 2] };
    return r;
}

static inline void store3( uniform float v[], int i, float3 value )
{
    v[3 * i + 0] = value.x;
    v[3 * i + 1] = value.y;
    v[3 * i + 2] = value.z;
}

// Same math as glm::intersectRaySphere (position + normal overload). dir must be normalized.
static inline bool intersectRaySphere( float3 origin, float3 dir, uniform float3 center, uniform float radius,
                                       float3& outPos, float3& outNormal )
{
    const uniform float eps = 1.1920929e-7f;  // FLT_EPSILON, same as GLM
    const uniform float r2 = radius * radius;

    const float3 diff = center - origin;
    const float t0 = dot3( diff, dir );
    const float d2 = dot3( diff, diff ) - t0 * t0;
    if( d2 > r2 )
    {
        return false;
    }

    const float t1 = sqrt( r2 - d2 );
    const float t = ( t0 > t1 + eps ) ? t0 - t1 : t0 + t1;
    if( t <= eps )
    {
        return false;
    }

    outPos = origin + dir * t;
    outNormal = ( outPos - center ) / radius;
    return true;
}

export void cul_intersectRaySphereBatch(
    uniform const float origins[],
    uniform const float directions[],
    uniform int32 count,
    uniform float centerX,
    uniform float centerY,
    uniform float centerZ,
    uniform float radius,
    uniform int32 outHit[],
    uniform float outPositions[],
    uniform float outNormals[] )
{
    const uniform float3 center = { centerX, centerY, centerZ };

    foreach( i = 0 ... count )
    {
        float3 pos = { 0.f, 0.f, 0.f };
        float3 normal = { 0.f, 0.f, 0.f };
        const bool hit = intersectRaySphere( load3( origins, i ), load3( directions, i ), center, radius, pos, normal );
        outHit[i] = hit ? 1 : 0;
        store3( outPositions, i, pos );
        store3( outNormals, i, normal );
    }
}