namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
struct List;
extern List* DAT_00C4BD40;
struct Node { int unk0; Node* next; };
struct List {
    Node* head; int tail;
    void FUN_00A0A5A0();
    __forceinline void Destroy() {
        if (this) {
            FUN_00A0A5A0();
            if (head) {
                OC3Ent::Face::FxFree(head, 12);
                head = 0;
            }
        }
        OC3Ent::Face::FxFree(DAT_00C4BD40, 8);
        DAT_00C4BD40 = 0;
    }
};
void FUN_00A0A7A0();
// Frees the FaceFX list and its allocated head.
// FUNCTION: 0x00A0B4D0
void FUN_00A0B4D0() {
    FUN_00A0A7A0();
    DAT_00C4BD40->Destroy();
}
