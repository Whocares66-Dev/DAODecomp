class CCCreature {
public:
    void OnManaStaminaChanged(float oldValue);
    void OnHealthChanged(float oldValue, int flag);
};

#include "CCCreatureStats.h"


// FUNCTION: 0x00719A00
void CCCreatureStats::NotifyPropertyChanged(int property, float oldValue, int flag) {
    CCCreature* c = creature;
    if (c != 0) {
        switch (property) {
        case 7:
            c->OnHealthChanged(oldValue, flag);
            break;
        case 8:
            c->OnManaStaminaChanged(oldValue);
            break;
        }
    }
}
