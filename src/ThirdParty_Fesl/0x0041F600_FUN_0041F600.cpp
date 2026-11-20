struct FeslNode;
struct FeslNodeVtable {
    void* unk0;
    void (__thiscall *unk4)(FeslNode*);
};
struct FeslNode {
    FeslNodeVtable* vtable;
    FeslNode* next;
};
// Invokes the second virtual function on each node in the list at offset 0xC.
// FUNCTION: 0x0041F600
void __fastcall FUN_0041F600(int* object)
{
    for (FeslNode* node = *(FeslNode**)((char*)object + 0xc); node; node = node->next)
        node->vtable->unk4(node);
}
