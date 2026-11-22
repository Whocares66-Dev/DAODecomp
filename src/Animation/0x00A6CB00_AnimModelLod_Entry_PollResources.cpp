#include "Resources.h"  // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template <class T> class ECDynArray {
public:
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& vec_at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T* At(unsigned i) {
        if (i < size()) return &vec_at(i);
        return &s_default;
    }
    static T s_default;
    T* first;
    T* last;
    int pad[9];
};
template <class T> T ECDynArray<T>::s_default;
}
namespace AnimModelLod {
class Entry {
public:
    bool PollResources();
    int pad0[8];
    ECBase::ECDynArray<Resources> resources;
    unsigned unk4C;
    bool unk50;
};
}
// FUNCTION: 0x00A6CB00
bool AnimModelLod::Entry::PollResources()
{
    if (!unk50) {
        unsigned count = resources.size();
        while (unk4C < count) {
            if (resources.At(unk4C)->State() == 1)
                return false;
            ++unk4C;
        }
        unk50 = true;
    }
    return unk50;
}
