#include <vector>
#include <string>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

// Keep string destruction out of line so the enclosing cleanup updates its EH state.
template<> std::basic_string<wchar_t>::~basic_string();

struct TintBlock {
    std::wstring name;
    Math::VectorUA4f colours[10];
    TintBlock();
    TintBlock(const TintBlock&);
    ~TintBlock();
};
inline TintBlock::~TintBlock() {}

template<> void std::vector<TintBlock>::_Destroy(TintBlock*, TintBlock*);

// Vector deallocates only an allocated, non-null buffer. Stating that fact
// recovers the original eax load before operator delete.
template<> inline void std::allocator<TintBlock>::deallocate(TintBlock* p, unsigned int) {
    __assume(p != 0);
    ::operator delete(p);
}

// FUNCTION: 0x006B0630 std::vector<TintBlock>::_Insert_n
template class std::vector<TintBlock>;
