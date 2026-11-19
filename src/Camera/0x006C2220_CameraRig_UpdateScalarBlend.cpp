namespace Math {
float __cdecl SineEaseLookup(float t);
}

class ScalarBlend {
public:
    char pad0[0x80];
    float t;
    float duration;
    float start;
    float end;
    int mode;
};

class CameraRig {
public:
    char pad0[0xa0];
    float fieldOfViewDegrees;
    bool UpdateScalarBlend(float dt, ScalarBlend* b);
};

// FUNCTION: 0x006C2220
bool CameraRig::UpdateScalarBlend(float dt, ScalarBlend* b)
{
    if ((unsigned)b->mode <= 3) {
        b->t = dt / b->duration + b->t;
    }
    if (b->duration != 0.0f && !(b->t >= 1.0f)) {
        float f = b->t;
        switch (b->mode) {
        case 1:
            f = Math::SineEaseLookup(f);
            break;
        case 2: {
            float s = Math::SineEaseLookup(f);
            f = s * 0.5 + f * 0.5;
            break;
        }
        case 3: {
            float z = f * 0.5 + 0.5;
            double d = Math::SineEaseLookup(z) - 0.5;
            f = d + d;
            break;
        }
        }
        fieldOfViewDegrees = (b->end - b->start) * f + b->start;
        return false;
    }
    fieldOfViewDegrees = b->end;
    return true;
}
