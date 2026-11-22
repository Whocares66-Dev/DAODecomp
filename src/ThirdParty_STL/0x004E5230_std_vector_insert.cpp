// Load the VC8 implementation under the names used by CTlkTable.h.
#define wstring VCWString
#define vector VCVector
#include <vector>
#undef vector
#undef wstring

// The shared declaration exposes the caller's lowered insert signature.
// Also declare the typed VC8 overload and its out-of-line insertion helper.
#define insert(...) insert(__VA_ARGS__); \
    void _Insert_n(_Vector_iterator<T, allocator<T> >, unsigned, const T&); \
    _Vector_iterator<T, allocator<T> > insert(_Vector_iterator<T, allocator<T> >, const T&)
#include "CTlkTable.h"
#undef insert

// FUNCTION: 0x004E5230 std::vector<CTlkTable::TlkEntry>::insert
template<>
std::vector<CTlkTable::TlkEntry>::iterator
std::vector<CTlkTable::TlkEntry>::insert(iterator where, const CTlkTable::TlkEntry& value) {
    unsigned offset = size() == 0 ? 0 : where - begin();
    _Insert_n(where, 1, value);
    return begin() + offset;
}
