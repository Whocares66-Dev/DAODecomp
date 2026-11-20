#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
struct Node { Node* left; Node* right; };
struct Allocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void deallocate(void*, int); };
extern Allocator* DAT_00c1d9e0;
class Unnamed_0042E5A0 {
public:
    char pad0[0x18];
    Node* unk18;
    char pad1c[4];
    Node* unk20;
    Node* unk24;
    void FUN_0042E5A0(Node* node);
};
// Recursively releases the left branches and iterates through the right branches.
// FUNCTION: 0x0042E5A0
void Unnamed_0042E5A0::FUN_0042E5A0(Node* node) {
    while (node) {
        FUN_0042E5A0(node->left);
        Node* next = node->right;
        if (node >= unk20 && node < unk24) {
            node->left = unk18;
            unk18 = node;
        } else {
            if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
            if (DAT_00c1d9e0) DAT_00c1d9e0->deallocate(node, 0);
            else free(node);
        }
        node = next;
    }
}

