#include "CooldownEntry.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T>
class ECList {
public:
    bool Contains(void* value);
    void push_back(void* value);
    int pad[4];
};
}

class CooldownTimer {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void SetValue(float v);
    int pad[3];
};

class CooldownManager {
public:
    void* Find(int ability, void* tag);
    void SetCooldown(int ability, void* tag, float duration);
    ECBase::ECList<void*> known;
    ECBase::ECList<void*> running;
};

extern const double DAT_00ADE210;

// FUNCTION: 0x0071D630
void CooldownManager::SetCooldown(int ability, void* tag, float duration)
{
    void* entry = Find(ability, tag);
    tag = entry;
    if (entry != 0) {
        if (known.Contains(&tag)) {
            if (duration < DAT_00ADE210) {
                duration = 0.0;
            }
            CooldownEntry* e = (CooldownEntry*)entry;
            e->duration = duration;
            reinterpret_cast<CooldownTimer*>(&e->timeLeft)->SetValue(duration);
            reinterpret_cast<CooldownTimer*>(&e->fractionLeft)->SetValue(1.0f);
            if (!running.Contains(&tag)) {
                running.push_back(&tag);
            }
        }
    }
}
