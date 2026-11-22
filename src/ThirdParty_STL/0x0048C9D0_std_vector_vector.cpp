// Isolate the VC8 string typedef from the record header's string declaration.
#define wstring VC8WideString
#include <vector>
#undef wstring
#include "Online/DatedRecord.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0048C9D0 std::vector<Online::DatedRecord>::~vector
template std::vector<Online::DatedRecord>::~vector();
