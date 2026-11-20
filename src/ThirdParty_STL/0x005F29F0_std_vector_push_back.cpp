#include <vector>
namespace AddInsManager { struct AddInEntry { int data[11]; AddInEntry(); AddInEntry(const AddInEntry&); ~AddInEntry(); AddInEntry& operator=(const AddInEntry&); }; }
// FUNCTION: 0x005F29F0 std::vector<AddInsManager::AddInEntry>::push_back
template class std::vector<AddInsManager::AddInEntry>;
