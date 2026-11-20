namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
template<class T> class GFxLogBase { public: virtual ~GFxLogBase() throw(); };
class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> { public: int pad[22]; virtual ~GFxCharacter() throw(); };
class GASObjectInterface { public: virtual void GetKind(); };
class GFxASCharacter : public GFxCharacter, public GASObjectInterface { public: int pad[11]; virtual ~GFxASCharacter() throw(); virtual void GetKind(); };
class GFxButtonCharacter : public GFxASCharacter {
public:
    void* unk9C;
    void* unkA0;
    int padA4[5];
    int* unkB8;
    void FUN_00951840(int);
    virtual void GetKind();
    virtual ~GFxButtonCharacter() throw();
};
// Releases the button character's allocated data and associated objects.
// FUNCTION: 0x00971A30
GFxButtonCharacter::~GFxButtonCharacter() throw() {
    GMemory::Free(unk9C);
    if (unkB8) {
        int* q = unkB8;
        ((void (__fastcall *)(int*, int))(*(void***)(q + 2))[1])(q, 0);
    }
    GFxButtonCharacter* a = (GFxButtonCharacter*)&unkA0;
    a->FUN_00951840(0);
    if (unkA0) GMemory::Free(unkA0);
}
