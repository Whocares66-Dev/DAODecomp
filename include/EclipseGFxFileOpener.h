#pragma once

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

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GFxState : public GRefCountBase<GFxState> {
public:
    virtual ~GFxState() throw();
    int unk10;
};

class GFxFileOpenerBase : public GFxState {};
struct GFxFile;
struct GFxLog;

class GFxFileOpener : public GFxFileOpenerBase {
public:
    virtual void* OpenFile(int file);
    virtual __int64 vfunction3(const char* path);
    virtual GFxFile* OpenFileChecked(const char* name, GFxLog* log);
};

class EclipseGFxFileOpener : public GFxFileOpener {
public:
    virtual void* OpenFile(int file);
};
