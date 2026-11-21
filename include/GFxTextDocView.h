#pragma once
struct EntryArray { int** data; unsigned size; };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[12]; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
struct Obj : EntryArray { void FUN_009B2970(); __forceinline ~Obj() { FUN_009B2970(); } char pad[0xe8]; };
struct Ref { char pad[8]; void** vtable; };
struct Ptr { Ref* p; __forceinline ~Ptr() { if (p) ((void (__fastcall *)(Ref*, int))p->vtable[1])(p, 0); } };
struct Item { void* data; void FUN_009244B0(int); };
class GFxTextDocView : public GRefCountBase<GFxTextDocView> {
public:
 virtual ~GFxTextDocView() throw();
 virtual void vfunction2(unsigned flags);
 virtual void FUN_009910E0(int* arg);
 Ptr p10, p14, p18; char* p1c; Item* p20; char pad24[8]; Obj unk2C; Ptr p11c; GRefCountBaseImpl ref120; char pad130[0x14]; Ptr p144; char pad148[6]; unsigned char unk14E;
};


