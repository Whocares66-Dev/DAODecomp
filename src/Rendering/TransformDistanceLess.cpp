#include "Renderer/TransformDistanceLess.h"

using namespace Renderer;

__declspec(align(16)) struct DistanceVec4
{
    float x, y, z, w;
    DistanceVec4()
    {
    }
    DistanceVec4(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

__forceinline DistanceVec4 TranslationOf(Transform *t)
{
    DistanceVec4 r;
    r.x = t->m[0][3];
    r.y = t->m[1][3];
    r.z = t->m[2][3];
    return r;
}

// From src/Rendering/0x0045B3B0_Renderer_TransformDistanceLess_operator.cpp
// FUNCTION: 0x0045B3B0
bool TransformDistanceLess::operator()(Transformable *a, Transformable *b)
{
    DistanceVec4 self(x, y, z);
    DistanceVec4 pa3 = TranslationOf(a->GetTransform());
    DistanceVec4 pa;
    pa.x = pa3.x;
    pa.y = pa3.y;
    pa.z = pa3.z;
    DistanceVec4 pb3 = TranslationOf(b->GetTransform());
    DistanceVec4 pb;
    pb.x = pb3.x;
    pb.y = pb3.y;
    pb.z = pb3.z;
    __m128 da = _mm_sub_ps(*(__m128 *)&pa, *(__m128 *)&self);
    __m128 db = _mm_sub_ps(*(__m128 *)&pb, *(__m128 *)&self);
    DistanceVec4 va;
    DistanceVec4 vb;
    *(__m128 *)&va = da;
    *(__m128 *)&vb = db;
    float la = va.x * va.x + va.y * va.y + va.z * va.z;
    float lb = vb.x * vb.x + vb.y * vb.y + vb.z * vb.z;
    return la < lb;
}
