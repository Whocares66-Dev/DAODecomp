// Candidate for 0x006EEB10 Vector_RemoveValue.

#include <string>
#include <vector>
#include <algorithm>

// FUNCTION: 0x006EEB10
void __fastcall Vector_RemoveValue(std::vector<std::wstring>* self, int, const std::wstring* value)
{
    self->erase(std::remove(self->begin(), self->end(), *value), self->end());
}
