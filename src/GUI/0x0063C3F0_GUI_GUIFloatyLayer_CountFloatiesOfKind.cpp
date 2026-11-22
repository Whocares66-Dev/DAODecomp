#include "Floaty.h"  // verified class header (tools/adopt.py)
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Core {
template<class K, class V> class Map {
public:
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i) const {
        if (entries.size()) {
            i.it = entries.begin();
            i.valid = true;
        } else {
            i.valid = false;
        }
    }
    __forceinline V const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            if (i.it == entries.end()) i.valid = false;
        }
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}

namespace GUI {
class GUIFloatyLayer {
public:
    Core::Map<unsigned, Floaty*> tree;
    unsigned CountFloatiesOfKind(unsigned objectId, int type);
};
}

// FUNCTION: 0x0063C3F0
unsigned GUI::GUIFloatyLayer::CountFloatiesOfKind(unsigned objectId, int type)
{
    unsigned count = 0;
    Core::Map<unsigned, Floaty*>::Iterator i;
    for (tree.Begin(i); i.valid; tree.Next(i)) {
        Floaty* f = tree.Value(i);
        if ((unsigned)f->unk10 == objectId && f->IsKind(type)) ++count;
    }
    return count;
}
