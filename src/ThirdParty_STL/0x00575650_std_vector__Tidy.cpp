// Resources.h supplies the game's std::wstring layout. Keep the STL's
// incidental wstring typedef separate while including vector.
#define wstring stl_wstring
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)

struct Elem4 {
    int value;
    ~Elem4() { ((Resources*)this)->Release(); }
};

// FUNCTION: 0x00575650 std::vector<Elem4>::_Tidy
template class std::vector<Elem4>;
