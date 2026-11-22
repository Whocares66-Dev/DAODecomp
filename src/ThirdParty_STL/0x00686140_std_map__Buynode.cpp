#include <crtdefs.h>
#undef _CRT_PACKING
#define _CRT_PACKING 4
#include <map>
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0[4];
    ECDynArray();
    ECDynArray(const ECDynArray&);
    ~ECDynArray();
    bool operator==(const ECDynArray&) const;
    bool operator<(const ECDynArray&) const;
};
}
// FUNCTION: 0x00686140 std::_Tree<std::_Tmap_traits<unsigned __int64,ECBase::ECDynArray<unsigned int>>>::_Buynode
template class std::map<unsigned __int64, ECBase::ECDynArray<unsigned int> >;
template class std::_Tree<std::_Tmap_traits<unsigned __int64, ECBase::ECDynArray<unsigned int>, std::less<unsigned __int64>, std::allocator<std::pair<const unsigned __int64, ECBase::ECDynArray<unsigned int> > >, false> >;
