namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
struct Node { int pad; Node* next; };
struct List { Node* head; int tail; };
// Frees every node in the circular list, then clears its head and tail.\n// FUNCTION: 0x00A0A5A0
void __fastcall FUN_00A0A5A0(List* this_, void*) {
    if (this_->head) {
        Node* q = this_->head->next;
        while (q != this_->head) {
            Node* current = q;
            q = q->next;
            OC3Ent::Face::FxFree(current, 0xc);
        }
        OC3Ent::Face::FxFree(this_->head, 0xc);
        this_->head = 0;
        this_->tail = 0;
    }
}
