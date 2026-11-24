#include "ECBase/ECString.h"
#include <vector>
// The record header carries its own legacy STL declarations.
namespace RecordLayout {
#include "Legacy/AddInRecordStandIns.h"
}
using RecordLayout::AddInRecord;
using RecordLayout::String;

namespace RecordLayout {
struct PrereqItem {
    std::wstring name;
    int unk1C;
    int unk20;
    std::wstring value;
};

}

namespace ECBase {
template<class T> class ECDynArray;
template<> class ECDynArray<AddInRecord> {
public:
    std::vector<AddInRecord> values;
    static AddInRecord s_default;
    unsigned int GetCount();
    __forceinline AddInRecord& At(unsigned int index) {
        if (index < values.size()) {
            return values[index];
        }
        return s_default;
    }
};
}

class AddInsManager {
public:
    ECBase::ECDynArray<AddInRecord> records0;
    bool HasPrerequisites(const String& uid);
};

// FUNCTION: 0x005F0950
bool AddInsManager::HasPrerequisites(const String& uid)
{
    for (unsigned int index = 0; index < records0.GetCount(); ++index) {
        const AddInRecord& record = records0.At(index);
        if ((ECBase::ECString&)(((String*)&record.w1c)->ToLowerAscii()) ==
            (const ECBase::ECString&)const_cast<String&>(uid).ToLowerAscii()) {
            return reinterpret_cast<const std::vector<RecordLayout::PrereqItem>&>(record.v294).size() > 0;
        }
    }
    return false;
}


