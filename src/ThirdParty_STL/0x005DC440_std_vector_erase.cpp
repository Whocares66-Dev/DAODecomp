#include <vector>
#include <string>

// Isolate the header's reconstructed STL declarations from the VC8 library.
#define wstring record_wstring
#define vector record_vector
#include "AddInRecord.h"
#undef vector
#undef wstring

// FUNCTION: 0x005DC440 std::vector<AddInRecord>::erase
template std::vector<AddInRecord>::iterator std::vector<AddInRecord>::erase(iterator);
template std::vector<AddInRecord>::iterator std::vector<AddInRecord>::erase(iterator, iterator);
