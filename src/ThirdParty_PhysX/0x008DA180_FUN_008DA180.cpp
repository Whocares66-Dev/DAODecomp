#include <stdlib.h>

struct FUN_008DA180_this {
    int* data;
    int count;
    int capacity;
    void Resize(int capacity);
};

// FUNCTION: 0x008DA180
void FUN_008DA180_this::Resize(int capacity)
{
    this->capacity = capacity;
    int* oldData = this->data;
    this->data = (int*)malloc(capacity * 4);
    for (int i = 0; i < this->count; ++i)
        this->data[i] = oldData[i];
    if (oldData)
        free(oldData);
}

