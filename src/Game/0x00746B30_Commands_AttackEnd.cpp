#include "CCObject.h"
#include "CCCreature.h"
class CCCreature;



class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    int AttackEnd(void* command, void* object);
};

// FUNCTION: 0x00746B30
int Commands::AttackEnd(void* command, void* object)
{
    CCCreature* c = ((CCObject*)object)->GetCreature();
    if (c != 0) {
        if (unk50 != 1) {
            if (c->HasRangedWeapon() == 1) {
                c->Play(1, 1.0f, -2.0f, 1);
            }
        }
        c->ClearRootMotionFlags();
    }
    return EndShared(command, object);
}
