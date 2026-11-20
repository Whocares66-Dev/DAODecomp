#include <vector>
#include <algorithm>

struct AddInRecord {
    int pad[0x2a4 / 4];
    bool operator==(const AddInRecord& o) const;
};

class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    int IndexOfAddInRecord(const AddInRecord& record);
};

// FUNCTION: 0x005F1910
int AddInsManager::IndexOfAddInRecord(const AddInRecord& record)
{
    std::vector<AddInRecord>::iterator it = std::find(records0.begin(), records0.end(), record);
    if (it == records0.end()) {
        return -1;
    }
    return (int)(it - records0.begin());
}
