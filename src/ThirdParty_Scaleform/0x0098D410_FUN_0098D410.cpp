extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GRefCountBaseImpl {
public:
 GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); bool SetRefCountMode(unsigned);
 int unk4; void* unk8; int unkC;
};
struct Holder { void* ptr; Holder() throw() : ptr(0) {} void Release(); };
int** __fastcall FUN_0090F280(int**);
class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
 int unk10; short unk14, unk16, unk18, unk1A, unk1C; Holder unk20; int unk24; char unk28; short unk2A;
 GFxTextParagraphFormat() throw() : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk24(0), unk28(0), unk2A(0) {}
 virtual ~GFxTextParagraphFormat() throw() { ((Holder*)this)->Release(); }
};
class GFxTextFormat : public GRefCountBaseImpl {
public:
 struct Ptr { int* p; Ptr() throw() { FUN_0090F280(&p); } }; Ptr unk10; Ptr unk14; int unk18, unk1C, unk20; short unk24, unk26; char unk28; short unk2A;
 GFxTextFormat() throw() : unk18(0), unk1C(0), unk20(0xff000000), unk24(0), unk26(0), unk28(0), unk2A(0) { SetRefCountMode(1); }
 virtual ~GFxTextFormat() throw();
};
struct Ops { void (__thiscall *AddRef)(void*); void (__fastcall *Release)(void*, int); };
struct Ref { int unk0, unk4; Ops* unk8; };
GFxTextParagraphFormat* __fastcall FUN_0098B850(void*, void*, GFxTextParagraphFormat* volatile);
GFxTextFormat* __fastcall FUN_0098B7D0(void*, void*, GFxTextFormat* volatile);
class GFxStyledText : public GRefCountBaseImpl {
public:
 Ref* unk10; int unk14, unk18, unk1C; GFxTextParagraphFormat* unk20; GFxTextFormat* unk24; char unk28;
 GFxStyledText(Ref*) throw();
 virtual ~GFxStyledText() throw();
};
// Initializes styled text and its default formats.
// FUNCTION: 0x0098D410
GFxStyledText::GFxStyledText(Ref* p) throw() {

 if (p) p->unk8->AddRef(p);
 unk10=p; unk14=0; unk18=0; unk1C=0; unk20=0; unk24=0; _ReadWriteBarrier(); unk28=0;
 { GFxTextParagraphFormat fmt; GFxTextParagraphFormat* q=((GFxTextParagraphFormat* (__thiscall *)(void*, GFxTextParagraphFormat*))FUN_0098B850)(p, &fmt); if (unk20) ((Ref*)unk20)->unk8->Release(unk20,0); unk20=q; }
 { GFxTextFormat fmt; GFxTextFormat* q=((GFxTextFormat* (__thiscall *)(void*, GFxTextFormat*))FUN_0098B7D0)(p, &fmt); if (unk24) ((Ref*)unk24)->unk8->Release(unk24,0); unk24=q; }
}



