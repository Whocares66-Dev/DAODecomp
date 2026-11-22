void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    bool empty() const { return size() == 0; }
    void _Xran() const;
    T& operator[](unsigned int pos) {
        if (!(pos < size())) _Xran();
        return *(_Myfirst + pos);
    }
    T& Get(int pos) {
        return pos < size() ? (*this)[pos] : s_default;
    }
};
}

#include "HostilityRow.h"

class GroupHostility {
public:
    std::vector<HostilityRow*>* hostility;
    HostilityRow* FindHostilityRow(unsigned int group);
};

// FUNCTION: 0x0064B830
HostilityRow* GroupHostility::FindHostilityRow(volatile unsigned int group)
{
    if (hostility == 0 || hostility->empty()) {
        return 0;
    }
    int lo = -1;
    int hi = hostility->size() - 1;
    while (hi - lo > 1) {
        int mid = (hi + lo) / 2;
        if (group <= hostility->Get(mid)->unk0) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    HostilityRow* row = hostility->Get(hi);
    if (row != 0 && row->unk0 == group) {
        return row;
    }
    return 0;
}
