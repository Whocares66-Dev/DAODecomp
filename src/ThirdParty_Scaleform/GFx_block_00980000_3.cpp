#include <windows.h>

void __stdcall FUN_009835B0(int* first, int* second, int value, int flag);

namespace GMemory { void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile long refs; char text[1]; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct Obj { void* FUN_0090FCC0(void*); };
struct FUN_009804B0Receiver { char pad[0x14]; int FUN_009804B0(const char*); };
// Lowercases a string and looks it up, retaining the resulting entry.

namespace GMemory { void __stdcall Free(void*); }
int** __fastcall FUN_0090F280(int**);
struct RCPtr { int* p; void FUN_0090F970(const char*); };
void FUN_0094F110(void*, const char*, ...);
struct Node { char* text; int unk04[3]; unsigned flags; unsigned size; };
struct Block { Node nodes[127]; Block* next; };
struct OtherBlock { char pad[0x7e0]; OtherBlock* next; void* allocation; };
struct TableEntry { int key; int value; };
struct Table { int unk0; unsigned count; TableEntry entries[1]; };
struct Ref { int unk0[2]; LONG refs; char text[1]; };
struct Log; struct LogVtable { void* unk0; void (__fastcall *release)(Log*, int); }; struct Log { char pad[8]; LogVtable* vtable; };
class FreeListOwner {
public:
 Table* table; int unk04; Block* blocks; int unk0c; OtherBlock* others; char pad14[0x18]; Log* log; Ref* name;
 void FUN_0097FE50(void*, unsigned);
 void FUN_009809A0();
};
// Releases string blocks, reports leaks, and frees associated storage.

// From src/ThirdParty_Scaleform/0x009808A0_FUN_009808A0.cpp
// FUNCTION: 0x009808A0
void __fastcall FUN_009808A0(int* self) {
    Object lower, temp;
    ((Obj*)temp.FUN_0090F2A0((const char*)self[0]))->FUN_0090FCC0(&lower);
    Data* d = temp.data;
    if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0) GMemory::Free(d);
    const char* text = lower.data->text;
    FUN_009804B0Receiver* receiver = (FUN_009804B0Receiver*)self[1];
    int result = receiver->FUN_009804B0(text);
    if (result != self[1] + 0x14) {
        self[2] = result;
        if (result != (int)self) ++*(int*)(result + 0xc);
    }
    d = lower.data;
    if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0) GMemory::Free(d);
}

// From src/ThirdParty_Scaleform/0x009809A0_FUN_009809A0.cpp
// FUNCTION: 0x009809A0
void FreeListOwner::FUN_009809A0() {
 RCPtr str;
 FUN_0090F280(&str.p);
 unsigned count = 0;
 while (blocks) {
  Block* block = blocks;
  blocks = block->next;
  Node* node = block->nodes;
  int n = 127;
  do {
   if (node->text) {
    if (count < 16) {
     str.FUN_0090F970(count > 0 ? ", '" : "'");
     str.FUN_0090F970(node->text);
     str.FUN_0090F970("'");
    }
    ++count;
    if (!(node->flags & 0x40000000)) FUN_0097FE50(node->text, node->size);
   }
   ++node;
  } while (--n);
  GMemory::Free(block);
 }
 while (others) {
  OtherBlock* block = others;
  void* allocation = block->allocation;
  others = block->next;
  GMemory::Free(allocation);
 }
 if (count && log) {
  FUN_0094F110((char*)log + 0x14, "ActionScript Memory leaks in movie '%s', including %d string nodes\n", name->text, count);
  FUN_0094F110((char*)log + 0x14, "Leaked string content: %s\n", (char*)str.p + 12);
 }
 { int* p = str.p; if (InterlockedExchangeAdd((LONG*)p + 2, -1) - 1 == 0) GMemory::Free(p); }
 { Ref* p = name; if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p); }
 if (log) log->vtable->release(log, 0);
 unsigned n;
 unsigned i;
 if (table) {
  i = 0;
  n = table->count;
  do { if (table->entries[i].key != -2) table->entries[i].key = -2; } while (++i <= n);
  GMemory::Free(table);
  table = 0;
 }
}

// From src/ThirdParty_Scaleform/0x009839A0_FUN_009839A0.cpp
// FUNCTION: 0x009839A0
int* __stdcall FUN_009839A0(int* first, int* second)
{
    FUN_009835B0(first, second, -1, 1);
    return first;
}
