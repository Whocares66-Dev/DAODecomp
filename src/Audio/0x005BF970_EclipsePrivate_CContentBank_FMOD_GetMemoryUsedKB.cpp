struct Handle;

struct HandleVtbl {
    void* slots[12];
    int (__stdcall *GetMemoryInfo)(Handle* self, int a, int b, unsigned* outBytes, int flags);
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
    virtual unsigned int GetMemoryUsedKB();
    virtual void GetGroupProperty();
};

class CContentBank_FMOD : public CContentBank {
public:
    virtual ~CContentBank_FMOD();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual unsigned int GetMemoryUsedKB();
    virtual void GetGroupProperty();
    void Unload();
private:
    char pad0[0x4c - 4];
public:
    Handle* handle;
};
}

// FUNCTION: 0x005BF970
unsigned int EclipsePrivate::CContentBank_FMOD::GetMemoryUsedKB()
{
    if (handle) {
        unsigned int bytes = 0;
        if (handle->vtbl->GetMemoryInfo(handle, -1, -1, &bytes, 0) == 0) {
            return bytes >> 10;
        }
    }
    return 0xffffffff;
}
