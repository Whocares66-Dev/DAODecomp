namespace GMemory { void __stdcall Free(void*); }
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); char pad[12]; };
struct State;
void __fastcall FUN_00991070(State*);
void __fastcall FUN_00993B80(char*);
struct Obj { void FUN_009B2970(); __forceinline ~Obj() { FUN_009B2970(); } char pad[0xf0]; };
struct Ref { char pad[8]; void** vtable; };
struct Ptr { Ref* p; __forceinline ~Ptr() { if (p) ((void (__fastcall *)(Ref*, int))p->vtable[1])(p, 0); } };
struct Item { void* data; void FUN_009244B0(int); };
struct GFxTextDocView : GRefCountBaseImpl {
 Ptr p10, p14, p18; char* p1c; Item* p20; char pad24[8]; Obj obj; Ptr p11c; GRefCountBaseImpl ref120; char pad130[0x14]; Ptr p144;
 virtual ~GFxTextDocView() throw();
};
// Releases the text document view and its owned resources.
// FUNCTION: 0x00994400
GFxTextDocView::~GFxTextDocView() throw() {
 FUN_00991070((State*)this);
 Item* item = p20; if (item) { item->FUN_009244B0(0); if (item->data) GMemory::Free(item->data); GMemory::Free(item); }
 char* p = p1c; p20 = 0; if (p) { FUN_00993B80(p); GMemory::Free(p); }
}

