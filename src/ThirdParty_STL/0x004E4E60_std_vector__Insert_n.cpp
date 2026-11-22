#define wstring VCWString
#include <vector>
#undef wstring
#include <windows.h>

// Keep the header's layout vector separate from the STL implementation.
namespace CTlkStd { using namespace std; }
#define std CTlkStd
#include "CTlkTable.h"
#undef std

// Isolate the helper declarations repeated by this legacy header.
#define wstring ResourcesWString
#define Stub ResourcesStub
#define ECString ResourcesECString
#define Resources ResourcesHeader
#include "Resources.h"
#undef Resources
#undef ECString
#undef Stub
#undef wstring

// FUNCTION: 0x004E4E60 std::vector<CTlkTable::TlkEntry>::_Insert_n
template class std::vector<CTlkTable::TlkEntry>;
