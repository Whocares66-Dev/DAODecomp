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
    char pad0[0x1C];
    Vector3 tintColor;
    void SetTintColor(const Vector3* color, bool skipCompare);
};

class AnimBaseWield : public AnimBase {
public:
    void SetTintColor(const Vector3* color, bool skipCompare);
    char pad1[0x230 - 0x28];
    AnimModelLods* weaponLods[2];
};

// FUNCTION: 0x00A67010
void AnimBaseWield::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (skipCompare || Vector3::NotEquals(color, &tintColor)) {
        AnimModelLods** p = weaponLods;
        int n = 2;
        do {
            if (*p != 0 && (*p)->currentModel != 0) {
                AnimModel* model = (*p)->currentModel;
                typedef void (__thiscall *SlotFn)(AnimModel*, const Vector3*);
                void** vt = *(void***)model;
                ((SlotFn)vt[0x10c / 4])(model, color);
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::SetTintColor(color, false);
}
