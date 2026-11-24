#include "AddInRecord.h"

class AddInsManager {
public:
    ECBase::ECDynArray<AddInRecord> records0;
    bool HasPrerequisites(const ECBase::ECString& uid);
};

// FUNCTION: 0x005F0950
bool AddInsManager::HasPrerequisites(const ECBase::ECString& uid)
{
    for (unsigned int index = 0; index < records0.GetCount(); ++index) {
        const AddInRecord& record = records0[index];
        if (record.w1c.ToLowerAscii() == uid.ToLowerAscii()) {
            return record.v294.size() > 0;
        }
    }
    return false;
}
