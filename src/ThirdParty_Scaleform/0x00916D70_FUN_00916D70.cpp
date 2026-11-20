#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned int) throw(); }
struct FileState { virtual void vf00(); virtual void vf04(); virtual bool vf08() throw(); };
struct StreamState { StreamState* FUN_00916BE0(FileState*) throw(); };
struct GRefCountBaseImpl {
    virtual ~GRefCountBaseImpl() throw();
    virtual void vf04();
    virtual bool vf08() throw();
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int) throw();
    int unk04, unk08, unk0C;
};
struct GFile : GRefCountBaseImpl {
    virtual ~GFile() throw();
    virtual void vf04();
    virtual bool vf08() throw();
    __forceinline GFile() throw() { SetRefCountMode(1); }
};
struct GZLibFile : GFile {
    virtual ~GZLibFile() throw();
    virtual void vf04();
    virtual bool vf08() throw();
    StreamState* unk10;
    GZLibFile(FileState*) throw();
};
inline void* operator new(size_t, void* p) { return p; }
// Initializes a compressed file stream when the supplied file is usable.
// FUNCTION: 0x00916D70
GZLibFile::GZLibFile(FileState* f) throw() : unk10(0) {
    if (f && f->vf08()) {
        void* p = GMemory::Alloc(0x1458);
        unk10 = p ? ((StreamState*)p)->FUN_00916BE0(f) : 0;
    }
}





