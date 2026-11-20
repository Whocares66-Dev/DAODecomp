struct GMatrix2D {
    float m[6];
    float GetX() const;
    float GetY() const;
    double GetXScale() const;
    double GetYScale() const;
    double GetRotation() const;
};
struct GFxDisplayTransform {
    int x, y;
    double xscale, yscale, rotation;
    float m[6];
};
struct GFxCharacterX {
    char pad0[0x48];
    GMatrix2D matrix;
    char pad60[0x84 - 0x60];
    GFxDisplayTransform* overrideXform;
    GFxDisplayTransform* GetDisplayTransform(GFxDisplayTransform* out) const;
};
// Fills out with the character's position, scale, rotation and matrix (or the cached override).
// FUNCTION: 0x0097BAB0
GFxDisplayTransform* GFxCharacterX::GetDisplayTransform(GFxDisplayTransform* out) const {
    GFxDisplayTransform* o = overrideXform;
    if (!o) {
        const GMatrix2D& mx = matrix;
        out->x = (int)mx.GetX();
        out->y = (int)mx.GetY();
        out->xscale = mx.GetXScale() * 100.0;
        out->yscale = mx.GetYScale() * 100.0;
        out->rotation = mx.GetRotation() * 180.0 / 3.141592653589793;
        out->m[0] = mx.m[0];
        out->m[1] = mx.m[1];
        out->m[2] = mx.m[2];
        out->m[3] = mx.m[3];
        out->m[4] = mx.m[4];
        out->m[5] = mx.m[5];
        return out;
    }
    out->x = o->x;
    out->y = o->y;
    out->xscale = o->xscale;
    out->yscale = o->yscale;
    out->rotation = o->rotation;
    out->m[0] = o->m[0];
    out->m[1] = o->m[1];
    out->m[2] = o->m[2];
    out->m[3] = o->m[3];
    out->m[4] = o->m[4];
    out->m[5] = o->m[5];
    return out;
}
