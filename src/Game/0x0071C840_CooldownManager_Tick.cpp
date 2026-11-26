#include "CooldownEntry.h"
#include "ECBase/ECList.h"

void __cdecl _invalid_parameter_noinfo();
class CCCreatureStats;
typedef ECBase::ECList<CooldownEntry*> CooldownList;

class CooldownManager {
public:
    void Tick(float dt);
    CooldownList known;
    CooldownList running;
    CCCreatureStats* stats;
};

// FUNCTION: 0x0071C840
void CooldownManager::Tick(float dt)
{
    typedef void (__thiscall *SetValueFn)(void*, float);
    CooldownList::Cursor it;
    CooldownEntry* cur = *running.GetFirst(&it);
    bool more = it.second;
    CooldownEntry* entry = cur;
    while (more == true) {
        float remaining = cur->timeLeft.Get();
        remaining = remaining - dt > 0.0f ? remaining - dt : 0.0f;
        ((SetValueFn)(*(void***)&cur->timeLeft)[21])(&cur->timeLeft, remaining);
        if (cur->duration > 0.0f)
            ((SetValueFn)(*(void***)&cur->fractionLeft)[21])(&cur->fractionLeft, remaining / cur->duration);
        else
            ((SetValueFn)(*(void***)&cur->fractionLeft)[21])(&cur->fractionLeft, 0.0f);
        CooldownEntry** next;
        if (remaining > 0.0f) {
            next = running.GetNext_0xC(&it);
            more = it.second;
            entry = cur = *next;
            continue;
        } else {
            CooldownList::Cursor tmp;
            running.erase(&tmp, &it);
            it = tmp;
            more = it.second;
            if (!known.Contains(&entry)) {
                delete cur;
            }
            if (it.second) {
                next = &(*it.first);
            } else {
                next = &running.unkC;
            }
        }
        cur = *next;
        entry = cur;
    }
}
