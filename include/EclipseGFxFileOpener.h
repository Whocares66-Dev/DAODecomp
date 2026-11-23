#pragma once
#include "GFxFileOpener.h"

namespace GMemory {
void* __stdcall Alloc(unsigned int size);
}

namespace GUI {
class ScaleformResourceFile {
public:
    static void* operator new(unsigned int size) {
        void* p = GMemory::Alloc(size);
        if (p != 0) {
            ((int*)p)[1] = 0x56471e89;
            ((int*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    ScaleformResourceFile(int file);
    int pad[0xe];
};
}

class EclipseGFxFileOpener : public GFxFileOpener {
public:
    virtual GSysFile* vfunction2(const char* file);
};
