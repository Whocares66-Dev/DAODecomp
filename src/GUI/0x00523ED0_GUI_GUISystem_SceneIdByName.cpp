#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {  }
namespace GUI { class GUIScene { public: int pad0[0x58 / 4]; ECBase::ECString name; }; }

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
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}

namespace GUI {
class GUISystem { public:
    int pad0[0x58 / 4];
    Core::Map<int, GUIScene*> scenes;
    int SceneIdByName(const ECBase::ECString& name);
};
}
// FUNCTION: 0x00523ED0
int GUI::GUISystem::SceneIdByName(const ECBase::ECString& name) {
    Core::Map<int, GUIScene*>::Iterator i;
    for (scenes.Begin(i); i.valid; scenes.Next(i)) {
        GUIScene* scene = scenes.Value(i);
        if (scene && scene->name == name)
            return scenes.Key(i);
    }
    return -1;
}
