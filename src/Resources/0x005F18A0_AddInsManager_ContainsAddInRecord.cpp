#include <vector>
#include <algorithm>

struct AddInRecord {
    int pad[11];
    bool operator==(const AddInRecord& o) const;
};

class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    bool ContainsAddInRecord(const AddInRecord& record);
};

// FUNCTION: 0x005F18A0
bool AddInsManager::ContainsAddInRecord(const AddInRecord& record)
{
    return std::find(records0.begin(), records0.end(), record) != records0.end();
}
