

void* operator_new(unsigned int size);
void operator_delete(void* p);
__forceinline void* operator new(unsigned int n, int) { return operator_new(n); }

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    T* operator[](unsigned int index);
    void push_back(const T& value);
    static T s_default;
    int Size() const { return first == 0 ? 0 : ((int)last - (int)first) >> 2; }
    bool IsEmpty() const { return first == 0 || Size() == 0; }
    T* At(unsigned i) { if(i < (unsigned)Size()) { if (!(i < (unsigned)Size())) _invalid_parameter_noinfo(); return first+i; } return &s_default; }
    int pad0;
    T* first;
    T* last;
};
}

#include "HostilityRow.h"

class GroupHostility {
public:
    HostilityRow* FindOrCreateHostilityRow(unsigned int group);
    std::vector<HostilityRow*>* hostility;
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
    if (hostility->IsEmpty()) {
        hostility->push_back(elem);
        return row;
    } {
        int lo = -1;
        int idx = hostility->Size() - 1;
        
        while (idx - lo > 1) {
            int mid = (idx + lo) / 2;
            HostilityRow* e = *hostility->At(mid);
            if (group < e->unk0) {
                idx = mid;
            } else if (group > e->unk0) {
                lo = mid;
            } else {
                row->Clear();
                operator_delete(row);
                return e;
            }
        }
        HostilityRow* e = *(*hostility)[idx];
        if (e->unk0 < group) {
            hostility->push_back(elem);
        } else {
            ((ECBase::ECDynArray<void*>*)hostility)->InsertAt((void**)&elem, idx);
        }
        return row;
    }
}


