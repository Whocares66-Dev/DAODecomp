void __cdecl _invalid_parameter_noinfo();
extern unsigned int DAT_00c348b4;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    int Size() const { return first == 0 ? 0 : (int)(last - first); }
    bool IsEmpty() const { return first == 0 || Size() == 0; }
    T& operator[](unsigned int i) {
        if (i < (unsigned int)Size()) {
            if (!(i < (unsigned int)Size())) _invalid_parameter_noinfo();
            return first[i];
        }
        return DAT_00c348b4;
    }
};
}

class HostilityRow {
public:
    int FindGroupIndex(unsigned int group);
    int IsHostileTo(unsigned int group);
    int unk0;
    ECBase::ECDynArray<unsigned int>* groups;
};

// FUNCTION: 0x0064B5B0
int HostilityRow::FindGroupIndex(unsigned int group) {
    if (groups == 0 || groups->IsEmpty()) {
        return -1;
    }
    int lo = -1;
    int hi = groups->Size() - 1;
    while (hi - lo > 1) {
        int mid = (hi + lo) / 2;
        if (group <= (*groups)[mid]) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    if ((*groups)[hi] == group) {
        return hi;
    }
    return -1;
}
