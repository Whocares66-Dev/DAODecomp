struct Node { void* unk0; unsigned unk4; char unk8, unk9; char padA[2]; Node* unkC; };
struct State { void* unk0; char unk4; char pad5[3]; Node* unk8; };
extern void (__cdecl *DAT_00C3FC60)(void*, unsigned);
// Releases a linked list and clears its owning state.
// FUNCTION: 0x00A084F0
void __fastcall FUN_00A084F0(State* state) {
    Node* node = state->unk8;
    while (node) {
        DAT_00C3FC60(node->unk0, node->unk4);
        node->unk0 = 0;
        node->unk4 = 0;
        node->unk8 = 0;
        node->unk9 = 0;
        Node* old = node;
        node = node->unkC;
        DAT_00C3FC60(old, 16);
    }
    state->unk8 = 0;
    state->unk0 = 0;
    state->unk4 = 0;
}

