#include <windows.h>
#include <xmmintrin.h>

void __cdecl operator_delete(void* p) throw();

struct StrTemp {
    int unk0;
    union {
        wchar_t inl[8];
        wchar_t* ptr;
    } u;
    int size;
    unsigned cap;
    ~StrTemp() throw() {
        if (cap >= 0x10)
            operator_delete(u.ptr);
    }
};

namespace std {
struct wstring {
    wstring();
    ~wstring();
    StrTemp FUN_004C3AE0();
    int pad[7];
};
}

namespace FMOD {
class Event {
public:
    static int __stdcall getProperty(void* ev, const char* name, void* value, int flag);
};
}

namespace Math {
union Vector4f {
    __m128 v;
    struct {
        float x, y, z, w;
    };
};
}

namespace EclipsePrivate {
class CContent {
public:
    virtual ~CContent();
    float directOcclusion;
    float reverbOcclusion;
    float panLevel;
    std::wstring eventPath;
    int pad1[2];
    Math::Vector4f position;
    Math::Vector4f orientation;
    Math::Vector4f velocity;
    CContent();
};

class CContent_FMOD : public CContent {
public:
    CContent_FMOD();
    virtual ~CContent_FMOD();
    virtual bool GetProperty(std::wstring* name, void* value);
    std::wstring wsA;
    std::wstring wsB;
    int unkA8;
    std::wstring wsC;
    int unkC8;
    unsigned char unkCC;
    unsigned char unkCD;
    char pad3[2];
    float unkD0;
    float unkD4;
    float unkD8;
    int unkDC;
};
}

// FUNCTION: 0x005C1EB0
bool EclipsePrivate::CContent_FMOD::GetProperty(std::wstring* name, void* value)
{
    if (unkA8 != 0) {
        StrTemp tmp = name->FUN_004C3AE0();
        void* p = tmp.cap >= 0x10 ? (void*)tmp.u.ptr : (void*)tmp.u.inl;
        int r = FMOD::Event::getProperty((void*)unkA8, (const char*)p, value, 1);
        if (r == 0)
            return true;
        return false;
    }
    return false;
}
