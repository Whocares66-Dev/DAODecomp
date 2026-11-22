#include <vector>
#include <string>

// Keep the header's ABI declarations distinct from the library templates.
#define wstring AddInRecordWstring
#define vector AddInRecordVector
#include "AddInRecord.h"
#undef vector
#undef wstring

// FUNCTION: 0x005DC4C0 std::vector<AddInRecord>::~vector
template std::vector<AddInRecord>::~vector();
