namespace GMemory { void* __stdcall Alloc(unsigned int); }
void* operator new(unsigned int n) { return GMemory::Alloc(n); }
inline void* operator new(unsigned int, void* p) { return p; }
class GFxSprite;
class GASMovieClipObject {
public:
    int unk0;
    int unk4;
    int unk8;
    GASMovieClipObject(void*, GFxSprite*);
};
class GFxSprite {
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void* vf43();
    int pad[107];
    GASMovieClipObject* unk1B0;
    GASMovieClipObject* FUN_0096CFA0();
};


// Lazily creates and stores the movie clip object.
// FUNCTION: 0x0096CFA0
GASMovieClipObject* GFxSprite::FUN_0096CFA0() {
    if (!unk1B0) {
        GASMovieClipObject* p = (GASMovieClipObject*)GMemory::Alloc(0x3c);
        if (p) {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
            p = new (p) GASMovieClipObject(vf43(), this);
        } else p = 0;
        GASMovieClipObject* old = unk1B0;
        if (old) ((void (__fastcall *)(GASMovieClipObject*, int))((void**)old->unk8)[1])(old, 0);
        unk1B0 = p;
        return p;
    }
    return *(GASMovieClipObject* volatile*)&unk1B0;
}




