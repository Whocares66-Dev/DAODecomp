#include <string.h>

struct Node;
struct NodeOps {
    void* unk0;
    void (__fastcall *release)(Node* self, int flag);
};
struct Node {
    int unk0;
    int unk4;
    NodeOps* ops;
};
struct Elem {
    int unk0;
    int unk4;
    Node* node;
    int unkC;
    int unk10;
};

struct ElemArray {
    Elem* data;
    int size;
    void FUN_00925040(int n);
    void FUN_00926580(int index);
};

// Removes the element at index, releasing its node, and shifts the rest down.
// FUNCTION: 0x00926580
void ElemArray::FUN_00926580(int index)
{
    if (size == 1) {
        FUN_00925040(0);
        return;
    }
    Node** slot = &data[index].node;
    if (*slot)
        (*slot)->ops->release(*slot, 0);
    memmove(&data[index], &data[index + 1], (size - index - 1) * sizeof(Elem));
    size--;
}
