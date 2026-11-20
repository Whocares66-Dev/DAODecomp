namespace GMemory { void* __stdcall Alloc(unsigned int); }
__forceinline void* operator new(unsigned int, void* p) throw() { return p; }
class GRefCountBaseImpl {
public:
    int unk4, unk8, unkC;
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
};
class GFxTextAllocator : public GRefCountBaseImpl {
public:
    int unk10, unk14, unk18;
    GFxTextAllocator() : unk10(0), unk14(0), unk18(1) {}
    virtual ~GFxTextAllocator() throw();
};
struct CallbackTable;
struct CallbackObject { int unk0, unk4; CallbackTable* unk8; };
struct CallbackTable { void* unk0; void (__fastcall *unk4)(CallbackObject*, int); };
struct { int pad0[4]; CallbackObject* unk10; };
// Lazily allocates a text allocator and releases the previous stored pointer.
// FUNCTION: 0x00956180
GFxTextAllocator* __fastcall FUN_00989E90(void* object) {
    CallbackObject** slot = (CallbackObject**)((char*)object + 0xdc);
    if (!*slot) {
        GFxTextAllocator* p = (GFxTextAllocator*)GMemory::Alloc(sizeof(GFxTextAllocator));
        if (p) {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
            p = new (p) GFxTextAllocator;
        } else p = 0;
        if (*slot) (*slot)->unk8->unk4(*slot, 0);
        *slot = (CallbackObject*)p;
        return p;
    }
    return (GFxTextAllocator*)*(CallbackObject* volatile*)slot;
}

