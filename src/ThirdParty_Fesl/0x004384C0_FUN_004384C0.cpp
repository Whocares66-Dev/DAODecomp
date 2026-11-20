namespace Fesl { class FeslDate { public: static int vftable; }; }
class Data { public: void FUN_0041CEC0(void*, int); };
struct Node {
    Node* next;
    int pad4[5];
    volatile int unk18;
    int pad1C[2];
    volatile int unk24;
};
class List {
public:
    Node* next;
    int pad4;
    Data data;
    ~List();
};
// Resets the embedded date objects and releases each node in the circular list.
// FUNCTION: 0x004384C0
List::~List() {
    Node* node = next;
    if (node != (Node*)this) {
        Node* old;
        do {
            old = node;
            node = node->next;
            old->unk24 = (int)&Fesl::FeslDate::vftable;
            old->unk18 = (int)&Fesl::FeslDate::vftable;
            data.FUN_0041CEC0(old, 0x78);
        } while (node != (Node*)this);
    }
}
