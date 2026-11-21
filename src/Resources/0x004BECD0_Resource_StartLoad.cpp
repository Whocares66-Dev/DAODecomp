#include <string.h>

namespace std {
class wstring {
public:
    int pad[7];
};
}

namespace Multithreading {
void Yield();
}

class Resource;

namespace ECResMan {
class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, int immediate);
    std::wstring name;
    int pad0[(0x68 - 0x20) / 4];
    bool closed;
};

class ResMan {
public:
    Resource* FindResource(void*, void*, int, int);
    bool Lock(char tryOnly);
    bool Unlock();
};

ResMan* Manager();
}

void* __cdecl operator_new(unsigned int size);

class Resource {
public:
    std::wstring name;                          // +0x0
    ECResMan::ResourceSource* source;           // +0x1C
    void* bytes;                                // +0x20
    int unk24;                                  // +0x24
    unsigned int offset;                        // +0x28
    unsigned int fileSize;                      // +0x2C
    unsigned int length;                        // +0x30
    int state;                                  // +0x34
    unsigned short unk38;
    unsigned char unk3A;
    bool unk3B;
    bool borrowed;
    bool read;

    int UpdateLoadState();
    void StartLoad(int a, int b, int c);
};

Resource* ReturnZero_16();

// FUNCTION: 0x004BECD0
void Resource::StartLoad(int a, int b, int c) {
    ECResMan::ResourceSource* src = source;
    if (!src->closed && state != 1 && state != 2 && length > 0) {
        state = 1;
        if (offset != 0xffffffff) {
            if (src->RequestRead(this, a, b, c) != true) {
                state = 3;
            }
        } else {
            Resource* other = ECResMan::Manager()->FindResource(this, &src->name, a, 0);
            if (other != this && other != 0) {
                int r = other->UpdateLoadState();
                while (r == 1) {
                    ECResMan::Manager()->Unlock();
                    Multithreading::Yield();
                    ECResMan::Manager()->Lock(0);
                    r = other->UpdateLoadState();
                }
                r = other->UpdateLoadState();
                if (r == 2) {
                    void* dst = operator_new(other->length);
                    bytes = dst;
                    if (dst != 0) {
                        memcpy(dst, other->bytes, other->length);
                        state = 2;
                        return;
                    }
                }
            }
            state = 3;
        }
    }
}



