namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    void AddRef();
    bool SetRefCountMode(unsigned int);
    virtual ~GRefCountBaseImpl() throw();
    int unk4;
    int unk8;
    int unkC;
};
class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual void f0();
        virtual void f1(void*);
        virtual void vfunction2(void*);
    };
    DataInterface* interfacePtr;
    void* key;
};
extern GFxResourceData::DataInterface DAT_00C17B84;
class GFxMovieDefImplKey : public GRefCountBaseImpl {
public:
    GRefCountBaseImpl* unk10;
    GRefCountBaseImpl* unk14;
    __forceinline GFxMovieDefImplKey(GRefCountBaseImpl* a, GRefCountBaseImpl* b) throw();
};
__forceinline GFxMovieDefImplKey::GFxMovieDefImplKey(GRefCountBaseImpl* a, GRefCountBaseImpl* b) throw() : GRefCountBaseImpl() {
    if (a) a->AddRef();
    unk10 = a;
    if (b) { void** vt = *(void***)((char*)b + 8); ((void (__thiscall*)(void*))vt[0])(b); }
    unk14 = b;
    SetRefCountMode(1);
}
inline void* operator new(unsigned int, void* p) { return p; }
// Creates resource data for a movie definition key.
// FUNCTION: 0x00917EC0
GFxResourceData* FUN_00917EC0(GFxResourceData* out, GRefCountBaseImpl* a, GRefCountBaseImpl* b) {
    void* mem = GMemory::Alloc(0x18);
    GFxMovieDefImplKey* p;
    if (mem) {
        ((int*)mem)[1] = 0x56471e89;
        ((unsigned*)mem)[2] = 0x9fe1234a;
        p = new(mem) GFxMovieDefImplKey(a,b);
    } else p = 0;
    { void** vt = *(void***)&DAT_00C17B84; ((void (__thiscall*)(void*, void*))vt[1])(&DAT_00C17B84, p); }
    out->interfacePtr = &DAT_00C17B84;
    out->key = p;
    if (p) { void** vt = *(void***)((char*)p + 8); ((void (__fastcall*)(void*, int))vt[1])(p, 0); }
    return out;
}






