struct FeslRecord { char data[0x60]; FeslRecord& operator=(const FeslRecord&); };
struct Node;
struct Iterator { Node* node; Iterator(Node* p): node(p) {} Iterator(const Iterator& x): node(x.node) {} };
namespace Fesl {
class FeslDate { public: Iterator* FUN_004387A0(Iterator*, Iterator, Iterator); };
class FeslDateTime {
public:
    Node* next;
    void FUN_00438560(Node*, Node*, Node*, int);
    FeslDateTime& FUN_00438E60(const FeslDateTime*);
};
}
struct Node { Node* next; Node* prev; FeslRecord value; };
// Copies linked records from another list and adjusts the destination length.
// FUNCTION: 0x00438E60
Fesl::FeslDateTime& Fesl::FeslDateTime::FUN_00438E60(const FeslDateTime* other) {
    const FeslDateTime* original = *(const FeslDateTime* volatile*)&other;
    if (this != original) {
        Node* first = next;
        Node* source = original->next;
        while (first != (Node*)this && source != (Node*)original) {
            first->value = source->value;
            first = first->next;
            source = source->next;
        }
        if (source == (Node*)original) {
            ((FeslDate*)this)->FUN_004387A0((Iterator*)&other, Iterator(first), Iterator((Node*)this));
        } else {
            FUN_00438560((Node*)this, source, (Node*)original, (int)*(const FeslDateTime* volatile*)&other);
        }
    }
    return *this;
}
