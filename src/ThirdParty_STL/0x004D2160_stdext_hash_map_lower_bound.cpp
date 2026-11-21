#include <stdlib.h>
#define ldiv_t div_t
#define ldiv(a,b) div((int)(a),(int)(b))
#include <hash_map>
// FUNCTION: 0x004D2160 stdext::_Hash::lower_bound
template class stdext::hash_map<unsigned int, int>;
