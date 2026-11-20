namespace Fesl {
class FeslDate {
public:
    virtual ~FeslDate() {}

    int** FUN_004387A0(int**, int*, int*);
};
}
void __stdcall FUN_0041CEC0(void*, int);
struct Node { Node* next; Node* prev; char pad[16]; Fesl::FeslDate date; };
// Removes nodes in a range and frees their associated entries.
// FUNCTION: 0x004387A0
int** Fesl::FeslDate::FUN_004387A0(int** out, int* first, int* last) {
    if (first != last) {
        FeslDate* allocator = (FeslDate*)((char*)this + 8);
        do {
            int* next = (int*)*first;
            Node* node = (Node*)next[1];
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->date.FeslDate::~FeslDate();
            ((void (__thiscall *)(FeslDate*, void*, int))FUN_0041CEC0)(allocator, node, 0x68);
            first = next;
        } while (first != last);
    }
    *out = last;
    return out;
}



