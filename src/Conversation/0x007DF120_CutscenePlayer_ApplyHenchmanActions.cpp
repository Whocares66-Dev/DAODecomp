#include <intrin.h>
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)
class Core { public: template<class T> void VectorRemoveValue(T value); };
namespace Gff4 {
class Block;
class GenericRef {
public:
    Block* block;
    unsigned int offset;
    unsigned int unk8;
    unsigned int unkC;

    unsigned int* GetStructReader(unsigned int* out);
};
}
using EC::Cutscene::Actor;

struct TargetActorAction : Actor::Action {
    unsigned int targetActorId;
};

// FUNCTION: 0x007DF120
void CutscenePlayer::ApplyHenchmanActions()
{
    if (henchmanActor) {
        for (int i = henchmanActor->actions.size()-1; i > 0; --i) {
            if (henchmanActor->actions[i]->type == 4)
                ((ECBase::ECDynArray<unsigned int>*)&henchmanActor->actions)->RemoveAt(i);
        }
        for (unsigned int i = 0; i < (henchmanActions ? *henchmanActions : 0); ++i) {
            struct { Gff4::Block* block; unsigned int offset; unsigned int a, b; } image = {henchmanActions1, henchmanActions2, 0, 0};
            _WriteBarrier();
            unsigned int value = henchmanActions[i*2+2];
            Gff4::GenericRef ref;
            ref.block = image.block;
            ref.unkC = *(unsigned short*)&henchmanActions[i*2+1];
            ref.offset = image.offset;
            ref.unk8 = value;
            unsigned int reader[4];
            ref.GetStructReader(reader);
            if (reader[3]) henchmanActor->AddAction(reader);
        }
        for (unsigned int j = 0; j < actors.size(); ++j) {
            Actor* a = actors[j];
            for (int k = a->actions.size()-1; k >= 0; --k) {
                EC::Cutscene::Actor::Action* local = a->actions[k];
                if (local->type == 0x1c && static_cast<TargetActorAction*>(local)->targetActorId == 0xee6b2800) {
                    if (a == henchmanActor)
                        { EC::Cutscene::Actor::Action* removed = local; ((Core*)&a->actions)->VectorRemoveValue<void*>(&removed); }
                    else
                        static_cast<TargetActorAction*>(local)->targetActorId = henchmanActor->actorId;
                }
            }
        }
    }
}
