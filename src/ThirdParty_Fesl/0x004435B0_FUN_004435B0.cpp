struct FeslValue { int unk0,unk4; __int64 unk8,unk10; };
struct FeslOwnerLink;
struct FeslInsertResult { FeslOwnerLink* node; bool inserted; };
struct FeslTree { int unk0; FeslOwnerLink* head; FeslOwnerLink** FUN_00442250(FeslOwnerLink**, FeslValue*); };
struct FeslBufferOwner { virtual void f0(); virtual FeslBufferOwner* f1(); int pad[0x37]; FeslTree tree; };
struct FeslOwnerLink { virtual void f0(); virtual FeslBufferOwner* f1(); FeslOwnerLink* next; };
struct OwnerSet { void FUN_00442F90(FeslInsertResult* out, FeslBufferOwner** key, int unused); };
struct FeslOwnerList {
 int pad[6];
 FeslOwnerLink* head;
 void FUN_004435B0(FeslValue* value, OwnerSet* set);
};
// Adds every listed owner whose tree holds the value to the given set.
// FUNCTION: 0x004435B0
void FeslOwnerList::FUN_004435B0(FeslValue* value, OwnerSet* set) {
 if (!value) return;
 FeslOwnerLink* first = head;
 if (first) {
 FeslOwnerLink* node = first;
 do {
   FeslBufferOwner* entry = 0;
   if (node) { entry = node->f1(); node = node->next; }
   FeslOwnerLink* it;
   FeslTree* tree = &entry->tree;
   tree->FUN_00442250(&it, value);
   if (it != (FeslOwnerLink*)&tree->head) {
     unsigned flag;
     *(bool*)&flag = false;
     FeslInsertResult result;
     FeslBufferOwner* e = entry;
     set->FUN_00442F90(&result, &e, flag);
   }
 } while (node);
 }
}
