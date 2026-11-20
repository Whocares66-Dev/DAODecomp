#include <stdio.h>
struct FeslNode { FeslNode* next; };
struct FeslAllocator {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void Free(void*, int);
};
extern FeslAllocator* DAT_00c1d9e0;
struct FeslList { int unk0; FeslNode* unk4; int unk8; };
// Frees each node and clears the three list fields.
// FUNCTION: 0x00420D60
void __fastcall FUN_00420D60(FeslList* list) {
 FeslNode* node = list->unk4;
 while (node) {
  FeslNode* next = node->next;
  if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
  DAT_00c1d9e0->Free(node, 0);
  node = next;
 }
 list->unk0 = 0; list->unk4 = 0; list->unk8 = 0;
}
