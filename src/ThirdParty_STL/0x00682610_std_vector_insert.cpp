#include <vector>
// FUNCTION: 0x00682610
void __fastcall FUN_00682610(std::vector<float>* self, void*, const float* value, unsigned index)
{
    if (index < self->size())
        self->insert(self->begin() + index, *value);
    else
        self->push_back(*value);
}
