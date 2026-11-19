struct Vector3 {
    float x, y, z;
    static bool NotEquals(const Vector3* a, const Vector3* b);
};

class AnimModel {
public:
    int pad0[1];
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    int pad0[0x18 / 4];
    AnimModelLods* modelLods;
    Vector3 tintColor;
    void SetTintColor(const Vector3* color, bool skipCompare);
};

// FUNCTION: 0x00A5D730
void AnimBase::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (!skipCompare && !Vector3::NotEquals(color, &tintColor)) {
        return;
    }
    volatile float* dst = (volatile float*)&tintColor;
    dst[0] = color->x;
    dst[1] = color->y;
    dst[2] = color->z;
    AnimModel* model = modelLods->currentModel;
    if (model != 0) {
        typedef void (__thiscall *SlotFn)(AnimModel*, const Vector3*);
        void** vt = *(void***)model;
        ((SlotFn)vt[0x10c / 4])(model, color);
    }
}
