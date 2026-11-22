#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* cap;
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& at(const unsigned& j) {
        if (first) {
            unsigned i = j;
            if (i < size()) return checked(i);
        }
        return s_default;
    }
    __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    static T s_default;
};
}
namespace InputMapper {
class InputMapper {
public:
    static KeyWord __cdecl MergeEvent(const unsigned& word, const unsigned& state);
    int IsKeyValidForEntry(unsigned index, unsigned* key);
    void* receiver;
    std::vector<Entry> texts;
};
}
// FUNCTION: 0x0087B970
int InputMapper::InputMapper::IsKeyValidForEntry(unsigned index, unsigned* key) {
    Entry& entry = texts.at(index);
    if (*key != 0) {
        unsigned state = entry.state;
        unsigned zero[2] = {0, 0};
        if (!(*reinterpret_cast<KeyWord*>(zero) != reinterpret_cast<const unsigned*>(&MergeEvent(*key, state)))) return 0;
    }
    return 1;
}
