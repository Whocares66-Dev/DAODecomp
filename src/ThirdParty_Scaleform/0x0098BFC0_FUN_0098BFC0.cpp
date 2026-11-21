struct CallbackObject;
struct CallbackTable { void* unk0; void (__fastcall *release)(CallbackObject*, int); };
struct CallbackObject { int unk0, unk4; CallbackTable* unk8; };
struct CallPtr { CallbackObject* p; CallPtr() throw() : p(0) {} ~CallPtr() throw() { if (p) p->unk8->release(p, 0); } };
class GFxTextFormat {
public:
    int unk0, unk4; CallbackTable* unk8; int unkC, unk10, unk14;
    CallPtr unk18; int unk1C, unk20; short unk24; unsigned short unk26; unsigned char unk28; union { unsigned short unk2A; struct { unsigned short padBits:9; unsigned short flag:1; }; };
    GFxTextFormat(const GFxTextFormat&) throw();
    ~GFxTextFormat() throw();
};
struct GFxTextAllocator;
GFxTextAllocator* __fastcall FUN_00989E90(void*);
GFxTextFormat* __fastcall FUN_0098B7D0(void*, void*, GFxTextFormat* volatile);
// Updates the stored format, clearing its referenced object when present.
// FUNCTION: 0x0098BFC0
void __fastcall FUN_0098BFC0(void* self, void*, GFxTextFormat* format) throw() {
    unsigned short bits = format->unk2A; bits >>= 9; if (((unsigned char)bits & 1 ? format->unk18 : CallPtr()).p) {
        GFxTextFormat copy(*format);
        if (copy.unk18.p) copy.unk18.p->unk8->release(copy.unk18.p, 0);
        copy.unk2A |= 0x200;
        copy.unk18.p = 0;
        GFxTextFormat* result = ((GFxTextFormat* (__thiscall *)(void*, GFxTextFormat*))FUN_0098B7D0)(FUN_00989E90(self), &copy);
        CallbackObject** slot = (CallbackObject**)((char*)self + 0x24);
        if (*slot) (*slot)->unk8->release(*slot, 0);
        *slot = (CallbackObject*)result;
    } else {
        GFxTextFormat* result = ((GFxTextFormat* (__thiscall *)(void*, GFxTextFormat*))FUN_0098B7D0)(FUN_00989E90(self), format);
        CallbackObject** slot = (CallbackObject**)((char*)self + 0x24);
        if (*slot) (*slot)->unk8->release(*slot, 0);
        *slot = (CallbackObject*)result;
    }
}





