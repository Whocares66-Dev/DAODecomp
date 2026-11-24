namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); void __cdecl FxFree(void*, unsigned); } }
struct Node { int value; Node* next; Node* prev; };
static struct {
    char pad[0x6080];
    struct List {
        Node* head;
        int count;
        __forceinline Node* get() {
            if (!head) {
                head = (Node*)OC3Ent::Face::FxAlloc(12);
                Node* sentinel = head;
                if (sentinel) { sentinel->next = 0; sentinel->prev = 0; }
                head->next = head;
                head->prev = head;
            }
            return head;
        }
        __forceinline void erase(Node* p) {
            if (p != get()) {
                p->prev->next = p->next;
                p->next->prev = p->prev;
                OC3Ent::Face::FxFree(p,12);
                --count;
            }
        }
    } list;
    // Removes the first matching value from the linked list.
    // FUNCTION: 0x00A0AC30
    void FUN_00A0AC30(int value) {
        Node* p = list.get()->next;
        Node* end = list.get();
        if (p != end) {
        while (p != end) {
            if (p->value == value) break;
            p = p->next;
            if (p == end) return;
        }
        if (p != list.head) {
            p->prev->next = p->next;
            p->next->prev = p->prev;
            OC3Ent::Face::FxFree(p,12);
            --list.count;
        }
        }
    }
} instance;
void use(int value) { instance.FUN_00A0AC30(value); }

