// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): COMPILER: real VC8 vector instantiation matches all 391 bytes, but compiler emits vector::_Ufill and vector::_Destroy calls; checker rejects these at +0x10f and +0x15c because folded target addresses are named std::_Uninitialized_fill_n and std::_Destroy_range. NAME: 0x005E6060 std::_Uninitialized_fill_n and 0x005E3C80 std::_Destroy_range cannot describe the actual compiler-generated vector member calls at these sites; exact real-header instantiation proves the call names.
#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> class ECDynArray {
public:
 int alloc; T* first; T* last; T* end;
 ECDynArray();
 ECDynArray(const ECDynArray&);
 ~ECDynArray();
 ECDynArray& operator=(const ECDynArray&);
 bool operator==(const ECDynArray&) const;
 bool operator<(const ECDynArray&) const;
};
}
typedef ECBase::ECDynArray<ECBase::ECString> Elem;
// FUNCTION: 0x005E6870 std::vector<ECBase::ECDynArray<ECBase::ECString> >::_Insert_n
template class std::vector<Elem>;
