#include "HostilityRow.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
// out of line in the exe
template<> void std::vector<HostilityRow*>::resize(size_type count);
class GroupHostility { public: ECBase::ECDynArray<HostilityRow*>* hostility; void ClearHostility(); };
// FUNCTION: 0x0064BE80
void GroupHostility::ClearHostility() {
 if (hostility) {
  int count = hostility->size();
  for (int i = count - 1; i >= 0; --i) {
   HostilityRow* row = (*hostility)[i];
   if (row) { row->Clear(); delete row; }
   hostility->RemoveAt(i);
  }
  hostility->resize(0);
 }
}
