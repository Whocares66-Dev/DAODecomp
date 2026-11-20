#include <vector>
namespace ECBase { class ECString { int d[7]; public: ECString(); ECString(const ECString&); ~ECString(); }; template<class T> class ECDynArray { int d[3]; }; }
typedef ECBase::ECDynArray<ECBase::ECString> Elem;
// FUNCTION: 0x005E6010 std::vector<ECBase::ECDynArray<ECBase::ECString> >::_Ucopy
template class std::vector<Elem>;
