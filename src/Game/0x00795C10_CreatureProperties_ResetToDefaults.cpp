#include "CreatureProperty.h"
extern const double DAT_00ADE210;
extern "C" void __cdecl _invalid_parameter_noinfo();

// This legacy specialization supplies the out-of-line size query used here;
// the primary vector declaration comes from CreatureProperty.h.
namespace std {
template <> class vector<unsigned int> {
public:
    unsigned int size();
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first+i);
    }
    __forceinline T* Slot(unsigned int i) {
        if (i < size()) return &(*this)[i];
        return &s_default;
    }
    static T s_default;
    int unk0;
    T* first;
    T* last;
    int unkC;
};
}

class CreatureProperties {
public:
    void ResetToDefaults();
    ECBase::ECDynArray<CreatureProperty*> properties;
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    bool dirty;
};

// FUNCTION: 0x00795C10
void CreatureProperties::ResetToDefaults()
{
    unsigned int i = 0;
    unsigned int n = ((std::vector<unsigned int>*)&properties)->size();
    if (n > 0) {
        do {
            float v1 = ((*properties.Slot(i))->minimum < DAT_00ADE210 ? 0.0f : (*properties.Slot(i))->minimum);
            float v = v1 < (*properties.Slot(i))->maximum
                ? ((*properties.Slot(i))->minimum < DAT_00ADE210 ? 0.0f : (*properties.Slot(i))->minimum)
                : (*properties.Slot(i))->maximum;
            (*properties.Slot(i))->SetBase(v);
            (*properties.Slot(i))->SetCurrent(v);
            ++i;
            n = ((std::vector<unsigned int>*)&properties)->size();
        } while (i < n);
    }
}
