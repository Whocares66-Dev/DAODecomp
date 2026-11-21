namespace Fesl { struct FeslDate { virtual void vf00(); ~FeslDate() {} int unk4; }; }
namespace Fesl { struct FeslDateTime : FeslDate { ~FeslDateTime() {} int unk8; }; }
struct Node { Node* next; Node* prev; int pad8[4]; Fesl::FeslDateTime unk18, unk24; int unk30[18]; };
void __stdcall FUN_0041CEC0(void*, int);
// Removes a range of linked nodes and returns the end iterator.
// FUNCTION: 0x004386F0
Node** __fastcall FUN_004386F0(void* owner, void*, Node** out, Node* first, Node* last) {
    while (first != last) {
        Node* next = first->next;
        Node* node = next->prev;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->unk24.Fesl::FeslDateTime::~FeslDateTime();
        node->unk18.Fesl::FeslDateTime::~FeslDateTime();
        ((void (__thiscall *)(void*, void*, int))FUN_0041CEC0)((char*)owner + 8, node, 0x78);
        first = next;
    }
    *out = last;
    return out;
}


