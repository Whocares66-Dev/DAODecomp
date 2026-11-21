namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct FxArray { char data[16]; void FUN_00A19360(void*, void*); };
struct FxData { char data[32]; void FUN_00A1BE80(void*); };
struct FxNode;
struct FxObject { char pad[12]; FxArray array; char pad1[32]; FxData data; char pad2[0x6024]; FxNode* head; void FUN_00A0A600(); };
struct FxItem { void FUN_00A0C5E0(FxObject*); };
struct FxNode { FxItem* item; FxNode* next; FxNode* prev; };
// Updates the arrays and visits each linked item.
// FUNCTION: 0x00A0A600
void FxObject::FUN_00A0A600() {
 data.FUN_00A1BE80(&array + 1);
 array.FUN_00A19360(&array + 1, &data);
 if (!head) {
  FxNode* p = (FxNode*)OC3Ent::Face::FxAlloc(12);
  head = p;
  if (p) { p->next = 0; p->prev = 0; }
  head->next = head; head->prev = head;
 }
 FxNode* node = head->next;
 if (!head) {
  FxNode* p = (FxNode*)OC3Ent::Face::FxAlloc(12);
  head = p;
  if (p) { p->next = 0; p->prev = 0; }
  head->next = head; head->prev = head;
 }
 FxNode* end = head;
 while (node != end) { node->item->FUN_00A0C5E0(this); node = node->next; }
}

