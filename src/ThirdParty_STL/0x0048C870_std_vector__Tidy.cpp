#include "Online/DatedRecord.h"
// Avoid stdexcept's conflicting wstring typedef; only _Tidy is instantiated.
#define _STDEXCEPT_
namespace std { class length_error; class out_of_range; class invalid_argument; }
#include <vector>
// FUNCTION: 0x0048C870 std::vector<Online::DatedRecord>::_Tidy
template void std::vector<Online::DatedRecord>::_Tidy();
