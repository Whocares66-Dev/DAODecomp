
// best attempt, score 5 (0 = match), GPT-6 Luna (Codex): Score 5; mismatches remain at +0x0, +0x4, +0x7, +0xb, +0xe, mainly output pointer in edx instead of eax and data pointer in eax instead of ecx. Tried reordered output/data accesses and volatile output/data pointers; volatile output improved score from 9 to 5 but did not match. One intermediate edit attempt had a PowerShell escaping compile error; restored best.cpp. Suspect register allocation from original source shape or LTCG context.
struct GASStringData { int pad0[3]; int refCount; };
struct Output { unsigned char type; GASStringData* value; };
struct GASStringObject { int pad0[12]; GASStringData* data; Output* vfunction3(Output* volatile out); };

struct Part {
    int unk0, unk4, unk8;
    void FUN_00980E50(const Part&);
};
struct Entry {
    int unk0, unk4;
    Part unk8;
    int unk14, unk18;
};
struct Collection {
    Entry* unk0;
    unsigned unk4;
    void FUN_009B6690(unsigned);
    void FUN_009B6780(const Collection&);
};
// Copies the entries from another collection after resizing.

class GArrayDataBase {
public:
    unsigned int** data;
    unsigned int count;
    void Resize(unsigned int newSize);
};

namespace GMemory {
void __stdcall Free(void* ptr);
}

struct GArrayElem {
    unsigned char kind;
    void FUN_00983360();
};

class GArrayOwner {
public:
    char pad0[0x34];
    GArrayDataBase items;   // 0x34
    void FUN_009B6A50();
};

// Removes the first element of the pointer array, freeing it, and shifts the rest down.

class Ctx; class StrNode;
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GASValue {
public:
 unsigned char type; char pad[15];
 GASValue() : type(0) {} 
 void* operator new(unsigned n) { return GMemory::Alloc(n); }
 double FUN_00983A20(Ctx*);
 void FUN_00983480(GASValue*);
};
class GASObject {
public:
 char pad[0x24]; GASValue** unk24; int unk28;
 bool vfunction4(Ctx*, GASValue*, GASValue*, StrNode*); bool FUN_009B6D50(Ctx*, GASValue*, GASValue*, StrNode*);
};
class GASArrayObject {
public:
 char pad[0x10]; GASObject object;
 void FUN_009B67F0(int);
};
namespace GMemory { void* __stdcall Alloc(unsigned); }
// Assigns an indexed array value or delegates to the object implementation.

// From src/ThirdParty_Scaleform/0x009B42D0_FUN_009B42D0.cpp
// FUNCTION: 0x009B42D0
Output* GASStringObject::vfunction3(Output* volatile out) {
    Output* result = out;
    GASStringData* data = this->data;
    data->refCount++;
    result->type = 5;
    result->value = data;
    return result;
}

// From src/ThirdParty_Scaleform/0x009B6780_FUN_009B6780.cpp
// FUNCTION: 0x009B6780
void Collection::FUN_009B6780(const Collection& other) {
    FUN_009B6690(other.unk4);
    for (unsigned i = 0; i < unk4; ++i) {
        Entry& src = other.unk0[i];
        Entry& dst = unk0[i];
        dst.unk0 = src.unk0;
        dst.unk4 = src.unk4;
        dst.unk8.FUN_00980E50(src.unk8);
        dst.unk14 = src.unk14;
        dst.unk18 = src.unk18;
    }
}

// From src/ThirdParty_Scaleform/0x009B6A50_FUN_009B6A50.cpp
// FUNCTION: 0x009B6A50
void GArrayOwner::FUN_009B6A50()
{
    if (items.count != 0) {
        GArrayDataBase* arr = &items;
        GArrayElem* e = (GArrayElem*)*arr->data;
        if (e) {
            if (e->kind >= 5)
                e->FUN_00983360();
            GMemory::Free(e);
        }
        for (unsigned int i = 1; i < items.count; i++)
            arr->data[i - 1] = arr->data[i];
        arr->data[items.count - 1] = 0;
        arr->Resize(items.count - 1);
    }
}

// From src/ThirdParty_Scaleform/0x009B6D50_FUN_009B6D50.cpp
// FUNCTION: 0x009B6D50
bool GASObject::FUN_009B6D50(Ctx* ctx, GASValue* key, GASValue* value, StrNode* node) {
 if (key->type == 3 || key->type == 4) {
  int index = (int)key->FUN_00983A20(ctx);
  if (index >= 0) {
   if (index >= unk28) ((GASArrayObject*)((char*)this - 0x10))->FUN_009B67F0(index + 1);
   if (!unk24[index]) {
    unk24[index] = new GASValue;
   }
   unk24[index]->FUN_00983480(value);
   return true;
  }
 }
 return vfunction4(ctx,key,value,node);
}
