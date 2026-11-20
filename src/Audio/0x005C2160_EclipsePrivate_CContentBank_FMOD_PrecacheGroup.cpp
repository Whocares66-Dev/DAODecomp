#include <windows.h>

namespace std {
struct wstring {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } d;
    unsigned int size;
    unsigned int res;
    int unk18;
    wstring();
    ~wstring();
};
}

struct Event;
struct EventVtbl {
    void* slot0;
    int (__stdcall* slot1)(Event* self, void* flag, int zero);
};
struct Event {
    EventVtbl* vtbl;
};

struct Handle;
struct HandleVtbl {
    void* slot0;
    void* slot1;
    int (__stdcall* slot2)(Handle* self, void* name, int zero, Event** out);
};
struct Handle {
    HandleVtbl* vtbl;
};

void __cdecl operator_delete(void* p) throw();
namespace ECBase { namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
} }

struct PrecacheStr {
    int unk0;
    union {
        void* p;
        int sso[4];
    } d;
    int size;
    unsigned int res;
    __forceinline ~PrecacheStr() {
        if (res >= 0x10) {
            operator_delete(d.p);
        }
    }
};

struct SoundKey {
    PrecacheStr FUN_004C3AE0();
};

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();
    virtual void Load();
    virtual bool PrecacheGroup(void* p, bool b);
    virtual void Precache();
    virtual unsigned int GetMemoryUsedKB();
    virtual void GetGroupProperty();
};

class CContentBank_FMOD : public CContentBank {
public:
    virtual ~CContentBank_FMOD();
    virtual void Load();
    virtual bool PrecacheGroup(void* p, bool b);
    virtual void Precache();
    virtual unsigned int GetMemoryUsedKB();
    virtual void GetGroupProperty();
    void Unload();
private:
    int pad0;
    int nameData[4];
    int nameSize;
    unsigned int nameRes;
    int pad1[(0x4c - 0x20) / 4];
public:
    Handle* handle;
};
}

// FUNCTION: 0x005C2160
bool EclipsePrivate::CContentBank_FMOD::PrecacheGroup(void* param_1, bool param_2)
{
    if (handle == 0) {
        return false;
    }
    PrecacheStr buf = ((SoundKey*)param_1)->FUN_004C3AE0();
    void* name = buf.d.p;
    if (buf.res < 0x10) {
        name = (void*)&buf.d;
    }
    Event* ev;
    int r = handle->vtbl->slot2(handle, name, 0, &ev);
    if (r == 0) {
        int rr;
        if (param_2) rr = ev->vtbl->slot1(ev, (void*)2, 0);
        else rr = ev->vtbl->slot1(ev, (void*)0, 0);
        if (rr == 0) {
            return true;
        }
        std::wstring tmp;
        void* namePtr = nameRes >= 8 ? *(void**)nameData : (void*)nameData;
        ECBase::ECString::Format((void*)&tmp, (unsigned short*)L" Failed to precache event group from fmod project %s", namePtr);
    }
    return false;
}
