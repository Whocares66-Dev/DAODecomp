namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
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
        void FUN_00A0A320(int*);
    } list;
    // Adds the value to the list if it is not already present.
    // FUNCTION: 0x00A0ABB0
    void FUN_00A0ABB0(int value) {
        Node* p = list.get()->next;
        Node* end = list.get();
        while (p != end) {
            if (p->value == value) return;
            p = p->next;
        }
        list.FUN_00A0A320(&value);
    }
} instance;
void use(int value) { instance.FUN_00A0ABB0(value); }

