
struct Node { int value; };
struct Object { int unk00, unk04, unk08, unk0C, unk10; Node node; Object* unk18; Node* unk1C; int unk20; unsigned unk24; int unk28; volatile int unk2C; int unk30; void FUN_00980080(Node**, unsigned); Object(); };
int** __fastcall FUN_0090F280(int** p);
unsigned FUN_0097FCD0(int a, int b);
Object::Object() {
    unk00 = 0; unk2C = 0; FUN_0090F280((int**)&unk30);
    unk08 = 0; unk04 = 0; unk0C = 0; unk10 = 0; unk20 = 1; unk28 = 0;
    unk24 = FUN_0097FCD0(0x00ADFF52, 0) | 0xc0000000;
    Node* local; node.value = 0x00ADFF52; unk18 = this; unk1C = &node; local = &node;
    FUN_00980080(&local, *(unsigned*)((char*)local + 0x10));
}

struct GMemory { static void __stdcall Free(void* ptr); };

struct Q;
struct QTable { int (__thiscall *fn)(Q* self); };
struct Q { int unk0; int unk4; QTable* table; };
static __forceinline void AddRef(Q* p)
{
    if (p)
        p->table->fn(p);
}
struct RefBlock { int refCount; char flag; };

struct RefHolder {
    RefBlock* block;
    Q* obj;
    Q** FUN_00980F50(Q** out);
};

// Drops the unshared block when set, then calls the object's first table function and returns the object.

struct RefObj { int pad[3]; int refs; void FUN_009802B0(); __forceinline void Release() { --refs; if (!refs) FUN_009802B0(); } };
struct Key { RefObj* p; };
struct Obj;
struct GASValue { int data[3]; void FUN_00980E00(const GASValue*, unsigned char); void FUN_00980BA0(Obj*, unsigned char); void FUN_00980BF0(); };
struct ContextData { int pad[4]; RefObj* object; Obj* FUN_00939590(const Key&); };
struct Context { int pad[30]; ContextData* data; };
struct Input { char type; char pad[3]; RefObj* object; };
// Retrieves a value associated with the referenced object in a context.

struct Ref { int pad[3]; int count; };
struct Inner { int pad[4]; Ref* at10; int pad2[41]; Ref* atB8; };
struct Param { int pad[30]; Inner* inner; };
struct Owner { unsigned char flag; int pad[29]; Inner* inner; void* Run(void**, Param*, int); };
void __stdcall FUN_009835B0(void*, void*, int, int);

// From src/ThirdParty_Scaleform/0x00980930_FUN_00980930.cpp
// FUNCTION: 0x00980930 Object::Object

// From src/ThirdParty_Scaleform/0x00980F50_FUN_00980F50.cpp
// FUNCTION: 0x00980F50
Q** RefHolder::FUN_00980F50(Q** out)
{
    if (obj != 0 && block->flag == 0) {
        RefBlock* b = block;
        if (b != 0 && --b->refCount == 0)
            GMemory::Free(b);
        block = 0;
        obj = 0;
    }
    Q* q = obj;
    AddRef(q);
    *out = q;
    return out;
}

// From src/ThirdParty_Scaleform/0x00982D40_FUN_00982D40.cpp
// FUNCTION: 0x00982D40
GASValue* __fastcall FUN_00982D40(Input* self, void*, GASValue* out, Context* context) {
 if (context && self->type == 11) {
  Key key; key.p = context->data->object; ++key.p->refs;
  RefObj* p = self->object; ++p->refs;
  key.p->Release();
  key.p = p;
  ContextData* data = context->data;
  Obj* obj = data->FUN_00939590(key);
  GASValue local;
  local.FUN_00980BA0(obj, 0);
  out->FUN_00980E00(&local, 0);
  local.FUN_00980BF0();
  key.p->Release();
 } else out->FUN_00980BA0(0, 0);
 return out;
}

// From src/ThirdParty_Scaleform/0x009839C0_FUN_009839C0.cpp
// FUNCTION: 0x009839C0
void* Owner::Run(void** out, Param* p, int mode) {
    if (!flag) {
        Ref* r;
        if (mode - 1U <= 5)
            r = p->inner->at10;
        else
            r = p->inner->atB8;
        *out = r;
        ++r->count;
        return out;
    }
    FUN_009835B0(out, p, -1, 0);
    return out;
}
