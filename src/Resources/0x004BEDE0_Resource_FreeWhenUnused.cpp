#include "Multithreading/Mutex.h"

// ReadRequest's header carries an older, layout-only mutex declaration.
// Isolate that declaration; operations use the full mutex interface above.
#define Mutex ReadRequestMutex
#include "ECResMan/ReadRequest.h"
#undef Mutex

// ResourceSource carries a partial Resource view, not the complete layout used
// by this Resource implementation.
#define Resource ResourceSourceResource
#include "ECResMan/ResourceSource.h"
#undef Resource

namespace ECMemory {
void __cdecl Free(void* p);
}

namespace ECResMan {
std::wstring GetFileExtension(std::wstring* path);
}

class Processor {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void Process(void* bytes, unsigned int length, void* resource);
    virtual bool vfC();
};

class Resource {
public:
    std::wstring name;
    ECResMan::ResourceSource* source;  // +0x1C
    void* bytes;                       // +0x20
    ECResMan::ReadRequest* request;    // +0x24
    unsigned int offset;               // +0x28
    unsigned int fileSize;             // +0x2C
    unsigned int length;               // +0x30
    int state;                         // +0x34
    unsigned short unk38;              // +0x38
    unsigned char unk3A;               // +0x3A
    bool unk3B;                        // +0x3B
    bool borrowed;                     // +0x3C
    bool read;                         // +0x3D

    bool FreeWhenUnused();
    void FreeReadRequest();
    static void* FindProcessor(void* extension);
};

// FUNCTION: 0x004BEDE0
bool Resource::FreeWhenUnused() {
    bool result = false;
    if (source->Lock(false)) {
        if (unk38 == 0 && !borrowed) {
            if (request != 0) {
                reinterpret_cast<Multithreading::Mutex&>(request->mutex).Lock(-1);
                int st = request->unk4;
                if (st == 1 || st == 2) {
                    ECResMan::ReadRequest* r = request;
                    r->unk4 = 4;
                    r = request;
                    reinterpret_cast<Multithreading::Mutex&>(r->mutex).Unlock();
                    request = 0;
                    (void)st;
                } else {
                    FreeReadRequest();
                    delete[] (unsigned char*)bytes;
                    bytes = 0;
                    unk3B = false;
                    state = 0;
                }
            }
            if (state == 2) {
                if (bytes != 0) {
                    Processor* p;
                    std::wstring ext = ECResMan::GetFileExtension(&name);
                    p = (Processor*)Resource::FindProcessor(&ext);
                    if (p != 0 && read) {
                        p->Process(bytes, length, this);
                        if (!p->vfC()) {
                            bytes = 0;
                        }
                    }
                    delete[] (unsigned char*)bytes;
                    bytes = 0;
                }
                state = 0;
                read = false;
                unk3B = false;
            }
            result = true;
        }
        source->Unlock();
    }
    return result;
}
