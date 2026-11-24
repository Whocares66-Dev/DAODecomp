

__forceinline void* operator new(unsigned int n, int) { return ::operator new(n); }


#include "HostilityRow.h"
#include "ECBase/ECDynArray.h"
// out of line in the exe
template<> void std::vector<HostilityRow*>::push_back(HostilityRow* const& value);

class GroupHostility {
public:
    HostilityRow* FindOrCreateHostilityRow(unsigned int group);
    ECBase::ECDynArray<HostilityRow*>* hostility;
};

// FUNCTION: 0x0064BF00
HostilityRow* GroupHostility::FindOrCreateHostilityRow(unsigned int group)
{
    HostilityRow* row = 0;
    if (hostility == 0) {
        return 0;
    }
    row = new (0) HostilityRow;
    HostilityRow* elem = row;
    if (row == 0) {
        return 0;
    }
    row->unk0 = group;
    if (hostility->empty()) {
        hostility->push_back(elem);
        return row;
    } {
        int lo = -1;
        int idx = hostility->size() - 1;
        
        while (idx - lo > 1) {
            int mid = (idx + lo) / 2;
            HostilityRow* e = (*hostility)[mid];
            if (group < e->unk0) {
                idx = mid;
            } else if (group > e->unk0) {
                lo = mid;
            } else {
                row->Clear();
                ::operator delete(row);
                return e;
            }
        }
        HostilityRow* e = *(HostilityRow**)hostility->GetAt(idx);
        if (e->unk0 < group) {
            hostility->push_back(elem);
        } else {
            hostility->InsertAt(elem, idx);
        }
        return row;
    }
}


