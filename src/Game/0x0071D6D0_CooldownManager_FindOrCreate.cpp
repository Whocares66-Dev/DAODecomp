#include "CooldownEntry.h"

namespace std {
template<class T>
class list {
public:
    list(int);
    ~list();
    __declspec(noalias) void push_back(void* value);
    int pad[4];
};
}

namespace ECBase {
template<class T>
class ECList {
public:
    __declspec(noalias) bool Contains(void* value);
    int pad[4];
};
}

class CooldownManager {
public:
    void* Find(int ability, void* tag);
    void* FindOrCreate(int ability, void* tag);
};

// FUNCTION: 0x0071D6D0
void* CooldownManager::FindOrCreate(int ability, void* tag)
{
    void* owner = tag;
    void* result = Find(ability, owner);
    void* entry = result;
    tag = result;
    bool missing = (result == 0);
    if (missing) {
        CooldownEntry* __restrict e = new CooldownEntry(ability, owner, 0.0f);
        result = e;
        entry = e;
        typedef void (__thiscall *SetValueFn)(void*, float);
        ((SetValueFn)(*(void***)&e->timeLeft)[21])(&e->timeLeft, 0.0f);
        ((SetValueFn)(*(void***)&e->fractionLeft)[21])(&e->fractionLeft, 0.0f);
    } else if (((ECBase::ECList<void*>*)this)->Contains(&entry)) {
        return result;
    }
    ((std::list<void*>*)this)->push_back(&entry);
    return result;
}
