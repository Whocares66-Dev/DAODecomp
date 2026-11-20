namespace OC3Ent { namespace Face {
struct FxAnimGroup { int pad0[5]; FxAnimGroup* next; int pad18; ~FxAnimGroup(); };
void FxFree(void*, int);
}}
// Frees the linked animation groups and their sentinel.
// FUNCTION: 0x00A0A8D0
void __fastcall FUN_00A0A8D0(OC3Ent::Face::FxAnimGroup** head)
{
    OC3Ent::Face::FxAnimGroup* first = *head;
    if (first) {
        OC3Ent::Face::FxAnimGroup* current = first->next;
        while (current != *head) {
            OC3Ent::Face::FxAnimGroup* old = current;
            current = current->next;
            old->~FxAnimGroup();
            OC3Ent::Face::FxFree(old, 0x1c);

        }
        if (*head) (*head)->~FxAnimGroup();
        OC3Ent::Face::FxFree(*head, 0x1c);
        *head = 0;
        head[1] = 0;
    }
}

