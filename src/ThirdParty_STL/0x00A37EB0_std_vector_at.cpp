#include <vector>

// Returns the indexed element's address, or the shared default when out of range.
// PtrVec::AtOrDefault is reused from the packet's identical matched function;
// it is a wrapper around the real VC8 vector, not the standard vector::at body.
// NAME: 0x00A37EB0 std::vector<?>::at cannot be right because VC8 at calls
// _Xran on failure, whereas this function returns the address of DAT_00C4BF28.
struct PtrVec : std::vector<void*> {
    void** AtOrDefault(unsigned int index);
};

extern void* DAT_00C4BF28;

// FUNCTION: 0x00A37EB0
void** PtrVec::AtOrDefault(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &DAT_00C4BF28;
}
