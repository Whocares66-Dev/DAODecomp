#include "TreeInstanceArray.h"
struct __declspec(align(16)) TreeInstance {
    int pad[20];
    ~TreeInstance();
};


// FUNCTION: 0x00A28840
void TreeInstanceArray::Clear()
{
    if (data) {
        delete[] data;
    }
    data = 0;
    count = 0;
}
