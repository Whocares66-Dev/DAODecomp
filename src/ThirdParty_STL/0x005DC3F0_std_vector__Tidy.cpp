#include "AddInRecord.h"

void __cdecl operator delete(void* memory);

static __forceinline void DestroyAddInRecords(AddInRecord* first, AddInRecord* last)
{
    for (; first != last; ++first)
        first->~AddInRecord();
}

// FUNCTION: 0x005DC3F0 std::vector<AddInRecord>::_Tidy
template<> void std::vector<AddInRecord>::_Tidy()
{
    if (pad[1] != 0) {
        DestroyAddInRecords(reinterpret_cast<AddInRecord*>(pad[1]),
                            reinterpret_cast<AddInRecord*>(pad[2]));
        operator delete(reinterpret_cast<void*>(pad[1]));
    }
    pad[1] = 0;
    pad[2] = 0;
    pad[3] = 0;
}
