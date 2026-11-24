#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
namespace InputMapper {
class InputMapper {
public:
    static KeyWord __cdecl MergeEvent(const unsigned& word, const unsigned& state);
    int IsKeyValidForEntry(unsigned index, unsigned* key);
    void* receiver;
    ECBase::ECDynArray<Entry> texts;
};
}
// FUNCTION: 0x0087B970
int InputMapper::InputMapper::IsKeyValidForEntry(unsigned index, unsigned* key) {
    Entry& entry = *texts.GetOrDefault(index);
    if (*key != 0) {
        unsigned state = entry.state;
        unsigned zero[2] = {0, 0};
        if (!(*reinterpret_cast<KeyWord*>(zero) != reinterpret_cast<const unsigned*>(&MergeEvent(*key, state)))) return 0;
    }
    return 1;
}
