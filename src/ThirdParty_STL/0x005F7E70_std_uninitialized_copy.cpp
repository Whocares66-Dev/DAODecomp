#include <vector>
#include <string>
struct AddInRecord { std::wstring name; int unk1C[78]; int sortKey; int unk158[83]; AddInRecord(); AddInRecord(const AddInRecord&); ~AddInRecord(); };
// FUNCTION: 0x005F7E70 std::vector<AddInRecord>::_Ucopy
template class std::vector<AddInRecord>;
