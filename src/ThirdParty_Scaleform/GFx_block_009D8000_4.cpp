#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLineStyle.h"  // verified class header (tools/adopt.py)

struct Entry { int next, hash; void* object; int unkC, unk10; };
struct Table { int a,b; Entry entries[1]; };
struct S { Table* table; char FUN_009D76C0(int,int,int); int FUN_009D86C0(int*,int); };
// Searches a chain for a matching key.

struct ChunkedByteBuffer { unsigned int position; unsigned int capacity; int unk8; unsigned char** pages; void FUN_009D79A0(unsigned int index); };
struct ByteWriter { ChunkedByteBuffer* buffer; void FUN_009D89B0(int value); };
// Writes the low two bytes of a value to the buffer.

struct GFxShapeWithStyles { GFxShapeWithStyles(unsigned int) throw(); void* operator new(unsigned int n) throw() { return GMemory::Alloc(n); } int pad[34]; };

extern unsigned int* __fastcall FUN_0094CA60(unsigned int*);
extern void* __fastcall FUN_009CED80(void*);
struct GFxDrawingContext : GRefCountBaseImpl {
    GFxShapeWithStyles* unk10;
    unsigned int unk14[14];
    unsigned int unk4c[10];
    unsigned int unk74[6];
    unsigned char unk8c, unk8d;
    virtual ~GFxDrawingContext() throw();
    GFxDrawingContext() throw();
};
// Initializes the drawing context and its shape and styles.

template<class T> struct GPoint;
struct GFxSprite;
struct Interface {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual bool unk0C(GPoint<float>* point, unsigned flags, GFxSprite* sprite);
};
struct Obj {
    int pad[4];
    Interface* unk10;
    bool FUN_009DBC80(bool);
    bool FUN_009DBE40(GPoint<float>* point, unsigned flags, GFxSprite* sprite);
};
// Updates the object state, then forwards the point, flags, and sprite to slot 3 of the object at +0x10.

// From src/ThirdParty_Scaleform/0x009D86C0_FUN_009D86C0.cpp
// FUNCTION: 0x009D86C0
int S::FUN_009D86C0(int* key, int index) {
 Entry* e = &table->entries[index];
 int i = index;
 if (e->next != -2 && e->hash == index) {
  do {
   if (e->hash == index && ((S*)e->object)->FUN_009D76C0(e->unk10,key[0],key[2])) return i;
   i = e->next;
   if (i == -1) break;
   e = &table->entries[i];
  } while (true);
 }
 return -1;
}

// From src/ThirdParty_Scaleform/0x009D89B0_FUN_009D89B0.cpp
// FUNCTION: 0x009D89B0
void ByteWriter::FUN_009D89B0(int value)
{
    ChunkedByteBuffer* b = buffer;
    unsigned int index = b->position >> 12;
    if (index >= b->capacity) b->FUN_009D79A0(index);
    unsigned char* page = b->pages[index];
    page[b->position & 0xfff] = (unsigned char)value;
    ++b->position;
    unsigned char byte = value >> 8;
    b = buffer;
    index = b->position >> 12;
    if (index >= b->capacity) b->FUN_009D79A0(index);
    b->pages[index][b->position & 0xfff] = byte;
    ++b->position;
}

// From src/ThirdParty_Scaleform/0x009DBBD0_FUN_009DBBD0.cpp
// FUNCTION: 0x009DBBD0
GFxDrawingContext::GFxDrawingContext() throw() {
    unk10 = new GFxShapeWithStyles(0x1fe2);
    FUN_0094CA60(unk14);
    FUN_009CED80(unk4c);
    ((GFxLineStyle*)unk74)->GFxLineStyle::GFxLineStyle();
    unk8c = 0;
    unk8d = 0;
}

// From src/ThirdParty_Scaleform/0x009DBE40_FUN_009DBE40.cpp
// FUNCTION: 0x009DBE40
bool Obj::FUN_009DBE40(GPoint<float>* point, unsigned flags, GFxSprite* sprite) {
    FUN_009DBC80(true);
    return unk10->unk0C(point, flags, sprite);
}
