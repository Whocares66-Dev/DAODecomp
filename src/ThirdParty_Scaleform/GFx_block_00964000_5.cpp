
struct Value { int x; Value(const Value& v) : x(v.x) {} };
struct Sub { void FUN_009DB6B0(int a, Value b); };
struct Outer { int pad[0xa4 / 4]; Sub sub; void FUN_00965110(int a, Value b); };
void __fastcall FUN_00964E90(Outer* self);
// Forwards two values to the subobject, then updates the outer object.

struct Node { char* text; int unk4; int hash; int unkC; unsigned unk10:31; unsigned flags:1; __forceinline bool active() { return flags ? true : false; } };
struct Key { Node* symbol; };
struct LookupData { int FUN_0094E080(int); };
struct Item;
struct Arg; struct Item; struct Collection { Item* FUN_009DACB0(Arg**, Key*); };
struct Arg { char pad0[0xb0]; Node* unkB0; Node* unkB4; char padB8[0x28]; Node* unkE0; char padE4[8]; Node* unkEC; Node* unkF0; };
unsigned __fastcall FUN_0097B170(void*);
void __fastcall FUN_009808A0(Node*);
long __cdecl FUN_0094D430(char*, char**, bool);

__forceinline char* GetText(Node* n) { return n->text; }
struct GFxSprite {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void* f21();
 char pad4[0x20]; void* unk24; char pad28[0x74]; LookupData* unk9C; char padA0[4]; Collection unkA4; char padA5[0x97]; Arg* unk13C;
 void* FUN_00965190(Key*, bool);
};
// Resolves a symbol against sprite special names and its member collection.

namespace GMemory { void* __stdcall Alloc(unsigned int); }
float FUN_00920110(float);
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxDrawingContext {
    int unk0, unk4; void** unk8;
    GFxDrawingContext() throw();
    void FUN_009DB7E0(float, float, float, float);
};
__forceinline GFxDrawingContext* MakeContext() {
    GFxDrawingContext* p = (GFxDrawingContext*)GMemory::Alloc(0x90);
    if (p) {
        p->unk4 = 0x56471e89;
        p->unk8 = (void**)0x9fe1234a;
        return new (p) GFxDrawingContext;
    }
    return 0;
}
struct FUN_00966A80_this {
    char pad0[0x1b4]; GFxDrawingContext* unk1B4;
    void FUN_0097B310();
    void FUN_00966A80(float, float, float, float);
};
// Creates a drawing context if needed and updates its rectangle.

// Forwards a printf-style message with flag 0x11 to the returned log object.
struct LogSink {
    virtual void v0();
    virtual void Message(int flags, const char* fmt, void* args);
};
struct Owner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual LogSink* GetLog();
};
struct Holder { char pad[0x10]; };

namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char unk4; };
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct Item { int unk0, unk4; ItemOps* unk8; };
struct Context { char pad0[0x30]; Ref* unk30; Item* unk34; };
// Clears an expired reference and returns its associated object.

struct Object {
    bool FUN_0092B830(int value);
    char pad[0xAB4];
    unsigned char unkAB4;
    int FUN_00966FA0(int value);
};

// From src/ThirdParty_Scaleform/0x00965110_FUN_00965110.cpp
// FUNCTION: 0x00965110
void Outer::FUN_00965110(int a, Value b) {
    sub.FUN_009DB6B0(a, b);
    FUN_00964E90(this);
}

// From src/ThirdParty_Scaleform/0x00965190_FUN_00965190.cpp
// FUNCTION: 0x00965190
void* GFxSprite::FUN_00965190(Key* key, bool allowIndex) {
 bool sensitive = FUN_0097B170(this) > 6;
 Node* sym = key->symbol;
 if (sym->active()) {
  if (sensitive) {
   if (unk13C->unkB0 == sym || unk13C->unkE0 == sym) return this;
   if (unk13C->unkB4 == sym || unk13C->unkF0 == sym) return unk24;
   if (unk13C->unkEC == sym) return f21();
  } else {
   if (!sym->hash) FUN_009808A0(sym);
   Arg* context = unk13C;
   sym = key->symbol;
   if (context->unkB0 == sym || context->unkE0->hash == sym->hash) return this;
   if (context->unkB4 == sym || context->unkF0->hash == sym->hash) return unk24;
   if (context->unkEC->hash == sym->hash) return f21();
  }
 }
 char* text = GetText(key->symbol);
 if (*text == '_' && allowIndex) {
  char* end = 0;
  long index = FUN_0094D430(GetText(sym), &end, sensitive);
  if (index != -1 && !*end) return (void*)unk9C->FUN_0094E080(index);
 }
 return unkA4.FUN_009DACB0(&unk13C, key);
}

// From src/ThirdParty_Scaleform/0x00966A80_FUN_00966A80.cpp
// FUNCTION: 0x00966A80
void FUN_00966A80_this::FUN_00966A80(float a, float b, float c, float d) {
    if (!unk1B4) {
        GFxDrawingContext* p = MakeContext();
        if (unk1B4) ((void (__fastcall *)(GFxDrawingContext*, int))unk1B4->unk8[1])(unk1B4, 0);
        unk1B4 = p;
    }
    unk1B4->FUN_009DB7E0(FUN_00920110(a), FUN_00920110(b), FUN_00920110(c), FUN_00920110(d));
    FUN_0097B310();
}

// From src/ThirdParty_Scaleform/0x00966E90_FUN_00966E90.cpp
// FUNCTION: 0x00966E90
void FUN_00966E90(Holder* h, const char* fmt, ...)
{
    Owner* o = h ? (Owner*)((char*)h - 0x10) : 0;
    LogSink* s = o->GetLog();
    if (s)
        s->Message(0x11, fmt, (char*)&fmt + 4);
}

// From src/ThirdParty_Scaleform/0x00966F30_FUN_00966F30.cpp
// FUNCTION: 0x00966F30
Item** __fastcall FUN_00966F30(Context* self, void*, Item** out) {
    if (self->unk34 && !self->unk30->unk4) {
        Ref* ptr = self->unk30;
        if (ptr && --ptr->count == 0) GMemory::Free(ptr);
        self->unk30 = 0;
        self->unk34 = 0;
    }
    Item* item = self->unk34;
    if (item) {
        item->unk8->first(item);
        item->unk8->first(item);
    }
    *out = item;
    if (item) item->unk8->second(item, 0);
    return out;
}

// From src/ThirdParty_Scaleform/0x00966FA0_FUN_00966FA0.cpp
// FUNCTION: 0x00966FA0
int Object::FUN_00966FA0(int value) {
    if (FUN_0092B830(value) && unkAB4) return 1;
    return 0;
}
