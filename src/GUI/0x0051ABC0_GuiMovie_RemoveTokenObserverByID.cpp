#include "Map.h"

namespace stdext {
struct hash_map {
    unsigned int erase(const void* key);
};
}

class MovieObserver {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy(int flags);
    int pad0[(0x80 - 4) / 4];
    int key;
};

class GuiMovie {
public:
    char pad0[0x3c];
    stdext::hash_map observers;
    char pad1[0x84 - 0x3c - sizeof(stdext::hash_map)];
    Map<unsigned int, MovieObserver*> tokenMap;
    void RemoveTokenObserverByID(unsigned int id);
};

// FUNCTION: 0x0051ABC0
void GuiMovie::RemoveTokenObserverByID(unsigned int id) {
    MovieObserver* obs = tokenMap.FindValue(id);
    if (obs != 0) {
        observers.erase((const void*)&obs->key);
        tokenMap.entries.erase(id);
        obs->Destroy(1);
    }
}
