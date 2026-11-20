#include <string.h>
struct Node {
    int unk0, unk4;
    void* unk8;
    int unkC;
    void FUN_009808A0();
    void FUN_009802B0();
};
struct Manager { Node* FUN_00980310(const char*, unsigned, int); };
struct Root { char pad0[0x10]; char unk10[0x22c]; Manager manager; };
struct Wrapper {
    Root* root;
    bool FUN_009BD2B0(Node** other, const char* text);
};
__forceinline Node* lookup(char* base, const char* text) { return ((Manager*)(base + 0x22c))->FUN_00980310(text, strlen(text), 0); }
// Compares the interned string for text with the supplied string node.
// FUNCTION: 0x009BD2B0
bool Wrapper::FUN_009BD2B0(Node** other, const char* text) {
    Node* node = lookup(root->unk10, text);
    ++node->unkC;
    if (!node->unk8) node->FUN_009808A0();
    if (!(*other)->unk8) (*other)->FUN_009808A0();
    bool result = node->unk8 == (*other)->unk8;
    if (--node->unkC == 0) node->FUN_009802B0();
    return result;
}

