namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct Stub { int GetDword_0x10(); };
struct Item { virtual Stub* Get(); virtual void unk04(); virtual void Destroy(int); };
struct Node { Item* item; Node* next; Node* prev; };
struct List { Node* head; int tail; };
extern List* DAT_00C4BD40;
extern unsigned char DAT_00C1B9C8;
void __fastcall FUN_00A0A5A0(List*);
__forceinline Node* Head(List* list) {
    if (!list->head) {
        Node* p = (Node*)OC3Ent::Face::FxAlloc(12);
        list->head = p;
        if (p) { p->next = 0; p->prev = 0; }
        list->head->next = list->head;
        list->head->prev = list->head;
    }
    return list->head;
}
// Destroys the list's objects and clears the list.
// FUNCTION: 0x00A0A7A0
void FUN_00A0A7A0() {
    if (DAT_00C4BD40) {
        if (DAT_00C1B9C8) {
            Node* node = Head(DAT_00C4BD40)->next;
            Node* end = Head(DAT_00C4BD40);
            while (node != end) {
                Item* item = node->item;
                int size = item->Get()->GetDword_0x10();
                item->Destroy(0);
                OC3Ent::Face::FxFree(item, size);
                node = node->next;
            }
        }
        FUN_00A0A5A0(DAT_00C4BD40);
    }
}

