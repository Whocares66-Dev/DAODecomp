namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char buf[28];
};
}

class AnimModelLods {
public:
    bool LoadModel(void* modelNames, void* async, unsigned int a, int b, int c, int d);
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool LoadModel(void* a, unsigned int name, int b, int c, Math::Vector4f* d, void* e, int f);
    bool SetPosition(Math::Vector4f* position);
    bool SetOrientation(void* orientation);
    void FormatModelKey(unsigned int value, void* dest);
};

// FUNCTION: 0x00A5CEB0
bool AnimBase::LoadModel(void* a, unsigned int name, int b, int c, Math::Vector4f* d, void* e, int f)
{
    std::wstring key;
    FormatModelKey(name, &key);
    bool ok = modelLods->LoadModel(a, &key, name, b, c, f);
    if (ok) {
        SetPosition(d);
        SetOrientation(e);
    }
    return ok;
}
