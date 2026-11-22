#include <xstring>
#include <algorithm>

// Supply the out-of-line VC8 copy assignment alongside the specialization's
// replace declaration. ECString.h otherwise leaves copy assignment implicit.
#define replace(...) operator=(const basic_string&); basic_string& replace(__VA_ARGS__)
#include "ECBase/ECString.h"
#undef replace

struct StringAllocator : std::allocator<std::wstring> {
    template<class T> struct rebind { typedef StringAllocator other; };
};
typedef std::vector<std::wstring, StringAllocator>::iterator Iter;

// FUNCTION: 0x006EB720 std::_Remove_copy
void* force_it = (void*)(Iter(*)(ECBase::ECString*, ECBase::ECString*, Iter, const ECBase::ECString&))&std::_Remove_copy<ECBase::ECString*, Iter, ECBase::ECString>;
