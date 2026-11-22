#include "Floaty.h"
#include "std/_Tree/const_iterator.h"

class CCObject;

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
    bool HasDescriptionFloaty(CCObject* owner);
};
}

// FUNCTION: 0x0063C320
bool GUI::GUIFloatyLayer::HasDescriptionFloaty(CCObject* owner)
{
    Core::Map<unsigned, Floaty*>::Iterator i;
    for (tree.Begin(i); i.valid; tree.Next(i)) {
        Floaty* f = tree.Value(i);
        if (f->unk10 == owner && f->IsKind(2) && f->HasStyle(4))
            return true;
    }
    return false;
}
