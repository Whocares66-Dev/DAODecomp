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
};
struct ElemArray {
    Elem* data;
    int size;
    void FUN_00986B80(int n);
    void FUN_00989720(int index);
};

// Removes an element, releases its node, and shifts the remaining elements down.
// FUNCTION: 0x00989720
void ElemArray::FUN_00989720(int index)
{
    if (size == 1) {
        FUN_00986B80(0);
        return;
    }
    Node** slot = &data[index].node;
    if (*slot)
        (*slot)->ops->release(*slot, 0);
    memmove(&data[index], &data[index + 1], (size - index - 1) * sizeof(Elem));
    size--;
}
