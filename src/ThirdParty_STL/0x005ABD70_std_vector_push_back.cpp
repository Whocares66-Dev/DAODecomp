// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x005ABD70 std::vector<Resources>::push_back
template void std::vector<Resources>::push_back(const Resources&);
