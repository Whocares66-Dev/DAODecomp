#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

// Keep the record header's legacy standard-type layouts separate from the STL.
#define wstring RecordWideString
#define vector RecordVector
#include "AddInRecord.h"
#undef vector
#undef wstring

// FUNCTION: 0x005F8B70 std::vector<AddInRecord>::push_back
template class std::vector<AddInRecord >;
