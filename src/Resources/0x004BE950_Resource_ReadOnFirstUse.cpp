// Add the two missing member declarations at the final Resource data member.
// This preserves the header's layout and the linkage used by other callers.
#define unk3A unk3A; void ReadOnFirstUse(); static void* FindProcessor(void* extension)
#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
#undef unk3A

namespace ECResMan {
ECBase::ECString GetFileExtension(ECBase::ECString* path);
}

class Processor {
public:
    virtual void vf0();
    virtual char Process(void* bytes, unsigned int size, Resource* r, void** out1, void** out2);
    virtual void vf8();
    virtual bool IsDone();
};

// ResourceSource.h leaves the load fields at +0x1C opaque.
struct ResourceLoadFields {
    ECResMan::ResourceSource* source;
    void* bytes;
    int unk24;
    int unk28;
    unsigned int fileSize;
    unsigned int length;
    int state;
};

struct ResourceReadFlags {
    bool borrowed;
    bool read;
};

void operator_delete(void* p);

// FUNCTION: 0x004BE950
void Resource::ReadOnFirstUse() {
    ResourceLoadFields& load = *reinterpret_cast<ResourceLoadFields*>(pad1C);
    ResourceReadFlags& flags = *reinterpret_cast<ResourceReadFlags*>(this + 1);
    if (flags.read) {
        return;
    }
    if (!load.source->Lock(false)) {
        return;
    }
    if (load.source->Decrypt(load.bytes, load.fileSize)) {
        char raw[8];
        void** out = (void**)raw;
        out[0] = 0;
        out[1] = 0;
        ECBase::ECString ext = ECResMan::GetFileExtension(&name);
        Processor* proc = (Processor*)FindProcessor(&ext);
        if (proc == 0) {
            load.state = 2;
        } else {
            void* o1 = 0;
            void* o2 = 0;
            if (proc->Process(load.bytes, load.fileSize, this, &o1, &o2) == 1) {
                if (!proc->IsDone()) {
                    if (!flags.borrowed) {
                        void* old = load.bytes;
                        operator_delete(old);
                    }
                    load.bytes = o1;
                }
                load.state = 2;
            } else {
                load.state = 3;
            }
        }
    } else {
        load.state = 3;
    }
    ECResMan::ResourceSource* source = load.source;
    flags.read = true;
    source->Unlock();
}
