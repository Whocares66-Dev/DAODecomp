#include <intrin.h>
#include "SmartData/CustomPolicyHelpers/MemberGetterFunctor.h"
#include "SmartData/CustomPolicyHelpers/MemberSetterFunctor.h"
class TlkString;
extern "C" void __cdecl _invalid_parameter_noinfo();
#pragma intrinsic(_ReadWriteBarrier)

namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    T *cap;
    int size();
    __forceinline unsigned count() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline unsigned capacity() const
    {
        return first == 0 ? 0 : (unsigned)(cap - first);
    }
    struct iterator
    {
        vector *owner;
        T *position;
    };
    iterator *insert(iterator *result, iterator where, const T &value);
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
};
} // namespace ECBase
namespace SmartData
{
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N> class Attribute
{
  public:
    T *Get();
    int pad[7];
};
} // namespace SmartData

namespace GUI
{
struct Getter
{
    float(__thiscall *function)(GUIPaperdoll *);
    int adjustment;
};

struct Setter
{
    void *function;
    int adjustment;
};

struct SliderEntry
{
    int id;          // +0x00
    char name[0x2c]; // +0x04
    Setter setFn;    // +0x30
    Getter getFn;    // +0x38
    bool integral;   // +0x40
    float min;       // +0x44
    float max;       // +0x48
    char pad4c[0x4];
};

template <class T> class AppearanceSlider
{
  public:
    AppearanceSlider(unsigned int group, const TlkString *name, float value, bool integral, float min, float max);
    char pad0[0xa8];
    void *getter; // +0xa8
    void *setter; // +0xac
    char pad1[0xf0 - 0xb0];
};

class GUICharGen
{
  public:
    char pad0[0x110];
    GUIPaperdoll *paperdoll110;
    int beardSliderIndex;
    char pad118[0x1c];
    typedef ECBase::ECDynArray<AppearanceSlider<float> *> DynArr;
    SmartData::Attribute<DynArr, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr134;
    void AddAppearanceSlider(int sliderId, int group, void *sliderDefs);
    __forceinline DynArr *ConfigureAndAppend(AppearanceSlider<float> *slider, GUIPaperdoll *paper, void *setFn,
                                             int setAdjust, const Getter &getFn)
    {
        AppearanceSlider<float> *value = slider;
        // The return iterator reuses the setter's temporary storage after binding.
        union {
            Setter setter;
            DynArr::iterator inserted;
        } temporary;
        temporary.setter.adjustment = setAdjust;
        slider->getter = SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUIPaperdoll>::Create(
            paper, reinterpret_cast<void *>(getFn.function), getFn.adjustment);
        slider->setter = SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUIPaperdoll>::Create(
            paper, setFn, static_cast<const volatile Setter &>(temporary.setter).adjustment);

        DynArr *arr = attr134.Get();
        if (arr->count() < arr->capacity())
        {
            AppearanceSlider<float> **end = arr->last;
            *end = slider;
            arr->last = end + 1;
        }
        else
        {
            AppearanceSlider<float> **where = arr->last;
            if (arr->first > where)
                _invalid_parameter_noinfo();
            DynArr::iterator end = {arr, where};
            arr->insert(&temporary.inserted, end, value);
        }
        return arr;
    }
};
} // namespace GUI

// FUNCTION: 0x00739B10
void GUI::GUICharGen::AddAppearanceSlider(int sliderId, int group, void *sliderDefs)
{
    static SliderEntry s_defaultSliderEntry;
    std::vector<SliderEntry> *defs = static_cast<std::vector<SliderEntry> *>(sliderDefs);
    unsigned i = 0;
    if (i < (unsigned)defs->size())
    {
        int byteOffset = 0;
        do
        {
            SliderEntry *entry;
            if (defs->first == 0 || !(i < (unsigned)(defs->last - defs->first)))
            {
                entry = &s_defaultSliderEntry;
            }
            else
            {
                SliderEntry *first = static_cast<SliderEntry *volatile &>(defs->first);
                entry = reinterpret_cast<SliderEntry *>(reinterpret_cast<char *>(first) + byteOffset);
            }
            if (entry->id == sliderId)
            {
                SliderEntry *selected;
                if (defs->first == 0 || !(i < (unsigned)(defs->last - defs->first)))
                {
                    selected = &s_defaultSliderEntry;
                }
                else
                {
                    _ReadWriteBarrier();
                    selected = defs->first + i;
                }
                if (selected == 0)
                    break;
                GUIPaperdoll *adjustedPaper;
                AppearanceSlider<float> *slider = new AppearanceSlider<float>(
                    group, reinterpret_cast<const TlkString *>(selected->name),
                    (adjustedPaper = reinterpret_cast<GUIPaperdoll *>(reinterpret_cast<char *>(paperdoll110) +
                                                                      selected->getFn.adjustment),
                     selected->getFn.function(adjustedPaper)),
                    selected->integral, selected->min, selected->max);
                DynArr *arr = ConfigureAndAppend(slider, paperdoll110, selected->setFn.function,
                                                 selected->setFn.adjustment, selected->getFn);
                if (sliderId == 0x2a)
                {
                    int n = (arr->first == 0) ? 0 : (int)(arr->last - arr->first);
                    beardSliderIndex = n - 1;
                }
                break;
            }
            ++i;
            byteOffset += sizeof(SliderEntry);
        } while (i < (unsigned)defs->size());
    }
}
