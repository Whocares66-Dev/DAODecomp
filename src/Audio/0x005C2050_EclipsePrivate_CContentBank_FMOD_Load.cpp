#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
void operator delete(void*) throw();
namespace std {
class string { public: int pad0; union { char buf[16]; char* ptr; } storage; unsigned size, capacity; ~string() { if (capacity >= 16) operator delete(storage.ptr); capacity=15; size=0; storage.buf[0]=0; } const char* c_str() const { return capacity >= 16 ? storage.ptr : storage.buf; } };
class wstring {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    unsigned int size;
    unsigned int capacity;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& o);
    wstring operator+(const wchar_t* b) const;
    string FUN_004C3AE0();
    const wchar_t* c_str() const {
        if (capacity >= 0x10) {
            return storage.ptr;
        }
        return storage.buf;
    }
};
}

struct FmodEventSystem;
struct FmodEventSystemVtbl {
    void* slots[9];
    int (__stdcall *GetEvent)(FmodEventSystem* self, const char* name, int flags, void* out);
};
struct FmodEventSystem {
    FmodEventSystemVtbl* vtbl;
};

extern FmodEventSystem* g_fmodEventSystem;

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();
    virtual bool Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual void GetMemoryUsedKB();
    virtual void GetGroupProperty();
};

class CContentBank_FMOD : public CContentBank {
public:
    virtual ~CContentBank_FMOD();
    virtual bool Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual void GetMemoryUsedKB();
    virtual void GetGroupProperty();
    void Unload();
private:
    std::wstring CContentBank_data;
    char pad0[0x4c - 4 - sizeof(std::wstring)];
public:
    void* handle;
};
}

// FUNCTION: 0x005C2050
bool EclipsePrivate::CContentBank_FMOD::Load()
{
    FmodEventSystem* fm = g_fmodEventSystem;
    if (fm == 0) {
        _ReadWriteBarrier();
        return false;
    }
    int hr;
    {
    std::wstring path;
    path = CContentBank_data.operator+(L".fev");
    hr = fm->vtbl->GetEvent(fm, path.FUN_004C3AE0().c_str(), 0, &handle);
    }
    if (hr != 0) { _ReadWriteBarrier(); return false; }
    return true;
}
