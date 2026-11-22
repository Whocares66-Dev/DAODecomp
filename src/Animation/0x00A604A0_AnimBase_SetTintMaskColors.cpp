#include <windows.h>
#include "Vec4Vector.h"  // verified class header (tools/adopt.py)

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

struct TintMaskValues {
    std::vector<Math::Vector4f> vector;
    int pad;
    TintMaskValues(unsigned int n) : vector(n) {}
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
        TintMaskValues storage(0);
        std::vector<Math::Vector4f>& values = storage.vector;
        reinterpret_cast<Vec4Vector*>(&values)->Reserve(10);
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
        ((ObjectWithMaterial*)node)->GetMaterialInstance()->SetVector4ArrayParameter(&name, reinterpret_cast<Vec4Vector*>(&values), false);
    }
    return true;
}
