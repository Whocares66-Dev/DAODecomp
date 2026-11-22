// The verified header models legacy STL members with its own layout classes.
// Give those classes distinct names alongside the compiler STL templates.
#define wstring AddInRecord_wstring
#define vector AddInRecord_vector
#include "AddInRecord.h"
#undef vector
#undef wstring
#include <vector>

// FUNCTION: 0x005F8710 std::vector<AddInRecord>::insert
template class std::vector<AddInRecord>;
