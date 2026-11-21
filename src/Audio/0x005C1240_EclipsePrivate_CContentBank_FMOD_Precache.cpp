struct Handle;
struct FmodEvent;

struct HandleVtbl {
    void (__stdcall *Release)(Handle* self);
    void* slot1;
    void* slot2;
    int (__stdcall *GetEventAt)(Handle* self, int index, int flags, FmodEvent** out);
    int (__stdcall *GetEventCount)(Handle* self, int* count);
};

struct Handle {
    HandleVtbl* vtbl;
};

struct FmodEventVtbl {
    void* slot0;
    int (__stdcall *SetMode)(FmodEvent* self, unsigned mode, int zero);
};

struct FmodEvent {
    FmodEventVtbl* vtbl;
};

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8];
    int size;
    unsigned res;
    int extra;
};
}

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual unsigned int GetMemoryUsedKB();
    virtual void GetGroupProperty();
};

class CContentBank_FMOD : public CContentBank {
public:
    virtual ~CContentBank_FMOD();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual bool Precache(bool param_1);
    virtual unsigned int GetMemoryUsedKB();
    virtual void GetGroupProperty();
    void Unload();
private:
    int pad0;
    int nameData[4];
    int nameSize;
    unsigned nameRes;
    char pad1[0x4c - 0x20];
public:
    Handle* handle;
};
}

// FUNCTION: 0x005C1240
bool EclipsePrivate::CContentBank_FMOD::Precache(bool param_1)
{
    if (handle == 0) {
        return false;
    }
    int count;
    if (handle->vtbl->GetEventCount(handle, &count) != 0) {
        return false;
    }
    int i = 0;
    while (i < count) {
        FmodEvent* ev;
        if (handle->vtbl->GetEventAt(handle, i, 0, &ev) == 0) {
            if ((param_1 ? ev->vtbl->SetMode(ev, 2, 0) : ev->vtbl->SetMode(ev, 0, 0)) == 0) {
                ++i;
                continue;
            }
            std::wstring msg;
            ECBase::ECString::Format(&msg, (unsigned short*)L" Failed to precache fmod project %s", nameRes >= 8 ? *(unsigned short**)nameData : (unsigned short*)nameData);
            return false;
        }
        {
            std::wstring msg;
            ECBase::ECString::Format(&msg, (unsigned short*)L" Failed to precache fmod project %s", nameRes >= 8 ? *(unsigned short**)nameData : (unsigned short*)nameData);
            return false;
        }
    }
    return true;
}
