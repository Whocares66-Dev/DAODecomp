#include "CVirtualMachineStack.h"

void __cdecl Free(void* p);

// FUNCTION: 0x00A2F330
void CVirtualMachineStack::Clear()
{
    if (this->tags != 0 && this->values != 0) {
        int index = this->sp;
        while (index = index - 1, index >= 0) {
            this->ClearCell(index);
        }
    }
    this->bp = 0;
    this->sp = 0;
    this->capacity = 0;
    if (this->tags != 0) {
        Free(this->tags);
        this->tags = 0;
    }
    if (this->values != 0) {
        Free(this->values);
        this->values = 0;
    }
}
