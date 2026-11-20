struct Node { int key; Node* next; Node* prev; };
struct Iter { Node* p; Iter(Node* x):p(x) {} Iter(const Iter& x):p(x.p) {} };
namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned int); } }
struct FUN_00A08C30_this { Node* head; int count; void Remove(int* key); };
// Removes entries matching key from a circular list and frees each removed node.
// FUNCTION: 0x00A08C30
void FUN_00A08C30_this::Remove(int* key) {
    if (head) {
        Iter p(head->next);
        while (p.p != head) {
            if (p.p->key == *key) {
                Node* old = p.p;
                p.p = p.p->next;
                
                old->prev->next = old->next;
                old->next->prev = old->prev;
                OC3Ent::Face::FxFree(old, 12);
                --count;
            } else p.p = p.p->next;
        }
    }
}

