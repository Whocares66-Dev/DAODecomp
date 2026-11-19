#include <windows.h>

namespace std {
template<class T> class vector {
public:
    float head;
    T* first;
    T* last;
    T* end;
    vector(int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

class wstring {
public:
    int pad[7];
    wstring(const wchar_t*);
    ~wstring();
};
}

namespace PtrVector_AtOrDefault {
    extern void* s_default;
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const std::wstring& name, const std::wstring& resourceName);
    void SetFloatParameter(const std::wstring& name, const float* value, bool flag);
};
}

class GoreElem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance* vf18();
};

class AnimModelLods {
public:
    char pad0[4];
    void* field4;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool ResetGore();
};

// FUNCTION: 0x00A60E50
bool AnimBase::ResetGore()
{
    void* cur = modelLods->field4;
    if (cur != 0) {
        float zero;
        std::vector<unsigned int> list(0);
        void* obj = modelLods->field4;
        ((void (__thiscall*)(void*, int, void*))(*(void***)obj)[0x68 / 4])(obj, 1, &list);
        int count = list.first == 0 ? 0 : (int)(list.last - list.first);
        for (int i = 0; i < count; ++i) {
            GoreElem** pp = list.first != 0 && (unsigned)i < (unsigned)(list.last - list.first)
                ? (GoreElem**)list.first + i
                : (GoreElem**)&PtrVector_AtOrDefault::s_default;
            GoreElem* elem = *pp;
            Graphics::MaterialObjectInstance* mo = elem->vf18();
            if (mo != 0) {
                {
                    std::wstring gore(L"Gore_Default");
                    std::wstring map(L"mml_tGoreMap");
                    mo->SetTextureParameter(map, gore);
                }
                zero = 0.0f;
                mo->SetFloatParameter(L"mml_fGoreThreshold", &zero, false);
            }
        }
    }
    return true;
}
