#include <xmmintrin.h>

struct AtmosphereVec4 {
    float x, y, z, w;
    AtmosphereVec4() : x(0.0), y(0.0), z(0.0), w(1.0) {}
};

class AtmosphereConstants {
public:
    void* operator=(void* source);
    float m00, m04, m08, m0c, m10, m14, m18, m1c, m20, m24, m28, m2c, m30, m34, m38, m3c;
    float m40, m44, m48, m4c, m50, m54, m58, m5c, m60, m64, m68, m6c, m70, m74, m78, m7c;
    float m80;
    int unk84;
    float m88;
    int pad8c;
    AtmosphereVec4 v90, va0, vb0, vc0, vd0, ve0, vf0, v100, v110;
    __m128 v120, v130, v140, v150;
    AtmosphereVec4 v160;
    void* unk170;
};

// FUNCTION: 0x00538490
void* AtmosphereConstants::operator=(void* source) {
    AtmosphereConstants* s = (AtmosphereConstants*)source;
    m00 = s->m00; m04 = s->m04; m08 = s->m08; m0c = s->m0c;
    m10 = s->m10; m14 = s->m14; m18 = s->m18; m1c = s->m1c;
    m20 = s->m20; m24 = s->m24; m28 = s->m28; m2c = s->m2c;
    m30 = s->m30; m34 = s->m34; m38 = s->m38; m3c = s->m3c;
    m40 = s->m40; m44 = s->m44; m48 = s->m48; m4c = s->m4c;
    m50 = s->m50; m54 = s->m54; m58 = s->m58; m5c = s->m5c;
    m60 = s->m60; m64 = s->m64; m68 = s->m68; m6c = s->m6c;
    m70 = s->m70; m74 = s->m74; m78 = s->m78; m7c = s->m7c;
    m80 = s->m80;
    unk84 = s->unk84;
    m88 = s->m88;
    if (&v90 != &s->v90) v90 = s->v90;
    if (&va0 != &s->va0) va0 = s->va0;
    if (&vb0 != &s->vb0) vb0 = s->vb0;
    if (&vc0 != &s->vc0) vc0 = s->vc0;
    if (&vd0 != &s->vd0) vd0 = s->vd0;
    if (&ve0 != &s->ve0) ve0 = s->ve0;
    if (&vf0 != &s->vf0) vf0 = s->vf0;
    if (&v100 != &s->v100) v100 = s->v100;
    if (&v110 != &s->v110) v110 = s->v110;
    v120 = s->v120;
    v130 = s->v130;
    v140 = s->v140;
    v150 = s->v150;
    if (&v160 != &s->v160) v160 = s->v160;
    unk170 = s->unk170;
    return this;
}
