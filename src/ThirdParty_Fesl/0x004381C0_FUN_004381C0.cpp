#include <intrin.h>
struct Node { Node* left; Node* right; int unk08; int unk0C; unsigned key; };
struct Iterator { Node* node; };
struct TreeLike { int unk00; Node* sentinel; int unk08; Node* root; Iterator FUN_004381C0(unsigned* key); };
// Finds the node matching the supplied key, or the sentinel.
// FUNCTION: 0x004381C0
Iterator TreeLike::FUN_004381C0(unsigned* key) {
    Node* sentinel = (Node*)((char*)this + 4);
    Node* node = root;
    Node* result = sentinel;
    if (node) do {
        if (node->key >= *key) { result = node; node = node->right; }
        else node = node->left;
    } while (node);
    _ReadWriteBarrier();
    Iterator out;
    if (result != sentinel && *(volatile unsigned*)key >= result->key) out.node = result;
    else out.node = sentinel;
    return out;
}
