#include <windows.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

int __cdecl atexit(void (__cdecl* func)(void));

namespace Math {

}

namespace ECBase {
template<class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* At(unsigned int index);
};
}

namespace Graphics {
struct MaterialObjectInstance {
    ECBase::ECDynArray<Math::VectorUA4f>* GetVector4ArrayParameter(const void* name);
};
}

struct TintSource {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* GetMaterialObject();
};

struct TintModel {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual TintSource* GetSource(int part);
};

// FUNCTION: 0x006AB170
void __cdecl ApplyTattooTintParameters(void* model, int part, void* tintBlock)
{
    static std::wstring s_tattooParametersParamName(L"mml_vTattooParameters");

    TintModel* obj = *(TintModel**)(*(char**)((char*)model + 0x18) + 4);
    TintSource* piVar2 = obj->GetSource(part);
    if (piVar2 != 0) {
        ECBase::ECDynArray<Math::VectorUA4f>* arr = ((Graphics::MaterialObjectInstance*)piVar2->GetMaterialObject())->GetVector4ArrayParameter(&s_tattooParametersParamName);
        if (arr != 0 && arr->first != 0) {
            int n = ((char*)arr->last - (char*)arr->first) >> 4;
            if ((unsigned)n > 1) {
                arr->At(1)->Math::VectorUA4f::VectorUA4f((char*)tintBlock + 0x4c);
            }
            if ((unsigned)n > 2) {
                arr->At(2)->Math::VectorUA4f::VectorUA4f((char*)tintBlock + 0x5c);
            }
            if ((unsigned)n > 3) {
                arr->At(3)->Math::VectorUA4f::VectorUA4f((char*)tintBlock + 0x6c);
            }
            if ((unsigned)n > 4) {
                arr->At(4)->Math::VectorUA4f::VectorUA4f((char*)tintBlock + 0x3c);
            }
        }
    }
}
