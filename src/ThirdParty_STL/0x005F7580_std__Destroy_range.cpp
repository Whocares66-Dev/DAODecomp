#include <vector>

struct AddInXmlEntry { int data[177]; ~AddInXmlEntry(); };

namespace std {
template<class T> void __stdcall _Destroy_range(T* first, T* last)
{
    for (; first != last; ++first)
        first->~T();
}
}

// FUNCTION: 0x005F7580 std::_Destroy_range<AddInXmlEntry*>
template void __stdcall std::_Destroy_range<AddInXmlEntry>(AddInXmlEntry*, AddInXmlEntry*);
