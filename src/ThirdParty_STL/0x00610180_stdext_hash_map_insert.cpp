#include <stdlib.h>
#define ldiv_t div_t
#define ldiv(a,b) div((int)(a),(int)(b))
#include <hash_map>
#undef ldiv
#undef ldiv_t
struct Value { int d[9]; };
// FUNCTION: 0x00610180 stdext::_Hash::insert
template class stdext::hash_map<unsigned int, Value>;
