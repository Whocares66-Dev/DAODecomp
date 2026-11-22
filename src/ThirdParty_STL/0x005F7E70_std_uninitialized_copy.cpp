// Keep the verified layout types distinct from the VC8 implementation types
// used to instantiate this standard-library function.
#define wstring AddInRecord_wstring
#define vector AddInRecord_vector
#include "AddInRecord.h"
#undef vector
#undef wstring
#include <vector>
#include <string>

// FUNCTION: 0x005F7E70 std::vector<AddInRecord>::_Ucopy
template class std::vector<AddInRecord>;
