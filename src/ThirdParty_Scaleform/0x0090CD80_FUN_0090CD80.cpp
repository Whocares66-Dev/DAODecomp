struct GFxZlibSupport {
    void* vfunction2(int arg);
};

struct GZLibFile {
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    int unkC;
    int unk10;
    GZLibFile(int arg) throw();
};

namespace GMemory { void* __stdcall Alloc(unsigned int size); }
#include <new>

// FUNCTION: 0x0090CD80
void* GFxZlibSupport::vfunction2(int arg) {
    GZLibFile* p = (GZLibFile*)GMemory::Alloc(0x14);
    if (p) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GZLibFile(arg);
    }
    return 0;
}
