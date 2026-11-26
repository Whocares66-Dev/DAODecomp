#include <string.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct ScaleformRef;
struct ScaleformRefOps {
    void (__fastcall *addRef)(ScaleformRef*);
    void (__fastcall *release)(ScaleformRef*, int);
};
struct ScaleformRef { int unk0; int unk4; ScaleformRefOps* unk8; };
struct ScaleformValue {
    ScaleformRef* unk0;
    int unk4;
    short unk8;
    int unkC, unk10, unk14, unk18, unk1C;
    ScaleformValue& FUN_009885E0(const ScaleformValue& other);
};
// Copies the value and updates its reference counts.

struct Ref;
struct RefOps { void (__thiscall *AddRef)(Ref*); void (__fastcall *Release)(Ref*, int); };
struct Ref { int unk0; int unk4; RefOps* unk8; };
struct Entry { int unk0; int unk4; Ref* unk8; };
struct Array {
    Entry* unk0; unsigned unk4;
    void FUN_00986B80(unsigned);
    void FUN_00988640(const Array&);
};
// Copies the array entries and updates their reference counts.

struct IndexRange;

struct IndexEntry {
    int start;
    int length;
    int unk08;

    __forceinline bool Contains(int value) const {
        return value >= start && value <= start + length - 1;
    }

    __forceinline bool AtEnd(int value) const {
        return start + length == value;
    }
};

struct IndexResult {
    IndexRange* owner;
    unsigned index;

    __forceinline IndexResult operator++(int);
    __forceinline bool Valid() const;
    __forceinline IndexEntry* operator->() const;
};

struct IndexRange {
    IndexEntry* entries;
    unsigned count;

    int FUN_00986170(int value);
    IndexResult FUN_00986DF0(int value);
    void FUN_009886C0(int value, int amount);
};

__forceinline IndexResult IndexResult::operator++(int) {
    IndexResult next = *this;
    if ((int)index < (int)owner->count)
        ++index;
    return next;
}

__forceinline bool IndexResult::Valid() const {
    return (int)index >= 0 && index < owner->count;
}

__forceinline IndexEntry* IndexResult::operator->() const {
    return &owner->entries[index];
}

IndexResult IndexRange::FUN_00986DF0(int value) {
    int index = FUN_00986170(value);
    IndexResult result;
    result.owner = this;
    result.index = 0;
    if (index < 0)
        result.index = 0;
    else if ((unsigned)index >= count)
        result.index = count - 1;
    else
        result.index = index;
    return result;
}

// Extends the range containing or ending at value and shifts the following ranges.

unsigned int __stdcall FUN_0090E7B0(const char**);
struct StreamCursor {
 const char* current; const char* next; const char* end; unsigned int ch; bool entities;
 void FUN_00986310(); void Advance();
 __forceinline bool AtEnd() const { return current>=end; }
 __forceinline void step() { current=next; if (entities && *next=='&') FUN_00986310(); else if(next<end) ch=FUN_0090E7B0(&next); }
};
struct Parser { unsigned int state; StreamCursor cursor; void FUN_00986ED0(); void FUN_00986FA0(); void FUN_00987050(); unsigned int FUN_00988750(); __forceinline void skip(); };
__forceinline void Parser::skip() {
 switch(state) {
 case 2: FUN_00986ED0();
 case 7: case 8: while(state==7 || state==8) FUN_00987050();
 case 9: if(cursor.ch!='>') return; cursor.Advance(); state=0x8002; return;
 case 3: while(!cursor.AtEnd() && cursor.ch!='<') cursor.step(); state=0x8003; return;
 case 4: while(!cursor.AtEnd() && cursor.ch!='>') cursor.step(); if(cursor.ch=='>') {cursor.Advance(); state=0x8004;} else state=1; return;
 default: break;
 }
}

// Advances the parser to its next state.

struct Node;
struct NodeOps {
    void* unk0;
    void (__fastcall *release)(Node* self, int flag);
};
struct Node {
    int unk0;
    int unk4;
    NodeOps* ops;
};
struct Elem {
    int unk0;
    int unk4;
    Node* node;
};
struct ElemArray {
    Elem* data;
    int size;
    void FUN_00986B80(int n);
    void FUN_00989720(int index);
};

// Removes an element, releases its node, and shifts the remaining elements down.

// Forwards its output argument to the member function of the target, passing this+0x10 and this, and returns the target.
struct Target_009898A0 { void FUN_009876B0(void* a, void* b, int c); };

class Owner_009898A0 {
public:
    char pad0[0x10];
    Target_009898A0* FUN_009898A0(Target_009898A0* param_1, int param_2);
};

struct Element { void Copy(int*); };
struct Buffer { int* data; int count; void Grow(int); void Insert(int*); };

class Target {
public:
    void FUN_00989790(unsigned int a, void* b);
};

// Forwards its argument and the value at +4 to the object at +0.
class Holder {
public:
    Target* target;
    unsigned int val;
    void FUN_00989AE0(void* p);
};

// Calls the element function of the array held in *this when the index is in range.

class GArr;

class GArr {
public:
    int unk0;
    unsigned int count;
    void FUN_00989720(int index);
};

class GIndexHolder {
public:
    GArr* arr;
    int index;
    // Calls arr->FUN_00989720(index) when 0 <= index < arr->count.
    void FUN_00989B20();
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
int** __fastcall FUN_0090F280(int**) throw();
struct GFxTextFormat : GRefCountBaseImpl {
    virtual ~GFxTextFormat() throw();
    int* unk10; int* unk14; volatile int unk18, unk1C; int unk20;
    short unk24, unk26; char unk28, pad29; short unk2A;
    __forceinline GFxTextFormat() throw() : GRefCountBaseImpl() {
        FUN_0090F280(&unk10); FUN_0090F280(&unk14);
        unk18 = 0; unk1C = 0; _ReadWriteBarrier(); unk20 = 0xff000000;
        unk24 = 0; unk26 = 0; unk28 = 0; unk2A = 0;
        SetRefCountMode(1);
    }
};
struct GFxTextParagraphFormat : GRefCountBaseImpl {
    virtual ~GFxTextParagraphFormat() throw();
    int unk10; short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24; char unk28, pad29; short unk2A;
    __forceinline GFxTextParagraphFormat() throw() : GRefCountBaseImpl() {
        unk10=0; unk14=0; unk16=0; unk18=0; unk1A=0; unk1C=0;
        unk20=0; unk24=0; unk28=0; unk2A=0;
    }
};
typedef struct { int unk0, unk4, unk8, unkC; GFxTextFormat text; GFxTextParagraphFormat paragraph; } Layout;
// Initializes the text and paragraph format members and clears the leading fields.

// From src/ThirdParty_Scaleform/0x009885E0_FUN_009885E0.cpp
// FUNCTION: 0x009885E0
ScaleformValue& ScaleformValue::FUN_009885E0(const ScaleformValue& other) {
    if (other.unk0) other.unk0->unk8->addRef(other.unk0);
    if (unk0) unk0->unk8->release(unk0, 0);
    unk0 = other.unk0;
    unk4 = other.unk4;
    unk8 = other.unk8;
    unkC = other.unkC;
    unk10 = other.unk10;
    unk14 = other.unk14;
    unk18 = other.unk18;
    unk1C = other.unk1C;
    return *this;
}

// From src/ThirdParty_Scaleform/0x00988640_FUN_00988640.cpp
// FUNCTION: 0x00988640
void Array::FUN_00988640(const Array& other) {
    FUN_00986B80(other.unk4);
    for (unsigned i = 0; i < unk4; ++i) {
        Entry* src = &other.unk0[i];
        Entry* dst = &unk0[i];
        dst->unk0 = src->unk0;
        dst->unk4 = src->unk4;
        Ref* incoming = src->unk8;
        if (incoming) incoming->unk8->AddRef(incoming);
        Ref* outgoing = dst->unk8;
        if (outgoing) outgoing->unk8->Release(outgoing, 0);
        dst->unk8 = src->unk8;
    }
}

// From src/ThirdParty_Scaleform/0x009886C0_FUN_009886C0.cpp
// FUNCTION: 0x009886C0
void IndexRange::FUN_009886C0(int value, int amount) {
    if (count > 0) {
        IndexResult it = FUN_00986DF0(value);
        if ((int)it.index < (int)it.owner->count) {
            IndexEntry* entry = &it.owner->entries[it.index];
            if (entry && (entry->Contains(value) || entry->AtEnd(value)))
                entry->length += amount;
        }

        for (it++; it.Valid(); it++)
            it->start += amount;
    }
}

// From src/ThirdParty_Scaleform/0x00988750_FUN_00988750.cpp
// FUNCTION: 0x00988750
unsigned int Parser::FUN_00988750() {
 if(state==1) return 1;
 if(!(state & 0x8000)) skip();
 if(state==1) return 1;
 scan: unsigned int result=0;
 while(!cursor.AtEnd() && result==0) {
 switch(cursor.ch) {
 case 0: result=1; break;
 case '<': cursor.step(); if(cursor.ch=='!') FUN_00986FA0(); else if(cursor.ch=='/') {cursor.Advance(); result=4;} else result=2; break;
 case '/': if(state==9 || state==6) { cursor.step(); if(cursor.ch!='>') result=1; else {cursor.step(); result=0x8005;} } else result=3; break;
 default: result=3; break;
 }
 }
 if(result==0) state=0x8000; else state=result; return state;
}

// From src/ThirdParty_Scaleform/0x00989720_FUN_00989720.cpp
// FUNCTION: 0x00989720
void ElemArray::FUN_00989720(int index)
{
    if (size == 1) {
        FUN_00986B80(0);
        return;
    }
    Node** slot = &data[index].node;
    if (*slot)
        (*slot)->ops->release(*slot, 0);
    memmove(&data[index], &data[index + 1], (size - index - 1) * sizeof(Elem));
    size--;
}

// From src/ThirdParty_Scaleform/0x009898A0_FUN_009898A0.cpp
// FUNCTION: 0x009898A0
Target_009898A0* Owner_009898A0::FUN_009898A0(Target_009898A0* param_1, int param_2)
{
    param_1->FUN_009876B0((char*)this + 0x10, this, param_2);
    return param_1;
}

// From src/ThirdParty_Scaleform/0x00989A00_FUN_00989A00.cpp
// FUNCTION: 0x00989A00
void Buffer::Insert(int* value) { unsigned index = count + 1; Grow(index); ((Element*)(data + index * 9 - 9))->Copy(value); }

// From src/ThirdParty_Scaleform/0x00989AE0_FUN_00989AE0.cpp
// FUNCTION: 0x00989AE0
void Holder::FUN_00989AE0(void* p)
{
    target->FUN_00989790(val, p);
}

// From src/ThirdParty_Scaleform/0x00989B20_FUN_00989B20.cpp
// FUNCTION: 0x00989B20
void GIndexHolder::FUN_00989B20() {
    int i = index;
    if (i >= 0 && (unsigned int)i < arr->count) {
        arr->FUN_00989720(i);
    }
}

// From src/ThirdParty_Scaleform/0x00989B40_FUN_00989B40.cpp
// FUNCTION: 0x00989B40
Layout* __fastcall FUN_00989B40(Layout* p) {
    p->unk0=0; p->unk4=0; p->unk8=0;
    p->text.GFxTextFormat::GFxTextFormat();
    p->paragraph.GFxTextParagraphFormat::GFxTextParagraphFormat();
    return p;
}
