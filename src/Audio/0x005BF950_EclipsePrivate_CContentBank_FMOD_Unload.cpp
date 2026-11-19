struct Handle;

struct HandleVtbl {
    void (__stdcall *Release)(Handle* self);
};

struct Handle {
    HandleVtbl* vtbl;
};

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual void GetMemoryUsedKB();
    virtual void GetGroupProperty();
};

class CContentBank_FMOD : public CContentBank {
public:
    virtual ~CContentBank_FMOD();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual void GetMemoryUsedKB();
    virtual void GetGroupProperty();
    void Unload();
private:
    char pad0[0x4c - 4];
public:
    Handle* handle;
};
}

// FUNCTION: 0x005BF950
void EclipsePrivate::CContentBank_FMOD::Unload()
{
    if (handle) {
        handle->vtbl->Release(handle);
        handle = 0;
    }
}
