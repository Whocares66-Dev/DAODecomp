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

// Isolate the verified header's layout-only standard types from the VC8 STL.
#define std AddInRecordHeaderStd
#include "AddInRecord.h"
#undef std

// FUNCTION: 0x005F4140 std::fill<AddInRecord*>
void* g_0_0 = (void*)(void(*)(AddInRecord*,AddInRecord*,const AddInRecord&))&std::fill<AddInRecord*,AddInRecord >;
