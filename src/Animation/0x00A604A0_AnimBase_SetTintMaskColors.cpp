#include <windows.h>

namespace Math {
    struct Vector4f { float x, y, z, w; };
}

namespace std {
    template<class T> class vector {
    public:
        T* first;
        T* last;
        T* end;
        vector(unsigned int count);
        void push_back(const T& value);
        void _Tidy() throw();
        ~vector() { _Tidy(); }
    };

    class wstring {
    public:
        int pad[7];
        wstring(const wchar_t* s);
        ~wstring();
    };
}

class Vec4Vector : public std::vector<Math::Vector4f> {
public:
    Vec4Vector(unsigned int n) : std::vector<Math::Vector4f>(n) {}
    void Reserve(unsigned int n);
    int pad;
};

namespace Graphics {
    class MaterialObjectInstance {
    public:
        void SetVector4ArrayParameter(std::wstring* name, Vec4Vector* value, bool byReference);
    };
}

class ObjectWithMaterial {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual Graphics::MaterialObjectInstance* GetMaterialInstance();
};

class AnimBase {
public:
    bool SetTintMaskColors(void* node, void* tintBlock);
};

// FUNCTION: 0x00A604A0
bool AnimBase::SetTintMaskColors(void* node, void* tintBlock)
{
    if (node != 0) {
        Vec4Vector values(0);
        values.Reserve(10);
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x1c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x2c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x4c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x8c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x5c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x9c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x6c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0xac));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x3c));
        values.push_back(*(Math::Vector4f*)((char*)tintBlock + 0x7c));
        std::wstring name(L"mml_vTintMaskColours");
        ((ObjectWithMaterial*)node)->GetMaterialInstance()->SetVector4ArrayParameter(&name, &values, false);
    }
    return true;
}
