class Stub {
public:
    float GetFloat_0xC();
};

class TargetPredicate {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual bool vf27();
};

class Creature {
public:
    char pad0[0x14];
    unsigned char type14;
    char pad15[0x70 - 0x15];
    TargetPredicate pred70;
    char pad74[0x23c - 0x74];
    unsigned char flag23c;
};

#define DAOH_STATIC_s_targetRadius float
#include <GameModeExplore.h>

namespace World {
float __cdecl DistanceToCamera(void* object);
}
unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

// FUNCTION: 0x0070BFA0
int __cdecl IsCreatureTargetCandidate(void* creature)
{
    Creature* c = (Creature*)creature;
    float dist = World::DistanceToCamera(creature);
    if (c->type14 == 6 && c->flag23c != 0) {
        if (c->pred70.vf27()) {
            Stub* s = (Stub*)&GameModeExplore::s_targetRadius;
            if ((double)dist <= (double)s->GetFloat_0xC()) {
                if (IsObjectOnScreen(creature, 0, 0, 0) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
