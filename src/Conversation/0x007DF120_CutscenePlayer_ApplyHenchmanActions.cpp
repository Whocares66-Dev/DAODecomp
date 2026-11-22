#include <intrin.h>
// Supply the member declarations missing from the partial layouts in Action.h.
#define stageOrientation stageOrientation; void ApplyHenchmanActions()
#define SnapToWalkmesh(args) SnapToWalkmesh(args); void* AddAction(void* reader)
#define DeleteAll(args) DeleteAll(args); void RemoveAt(unsigned int index)
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#undef DeleteAll
#undef SnapToWalkmesh
#undef stageOrientation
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

struct ActorWithActions : Actor {
    unsigned int& ActorId() { return reinterpret_cast<unsigned int&>(pad0[0x1c / 4]); }
    char pad154[0x518 - 0x154];
    ECBase::ECDynArray<Action*> actions;

};



struct HenchmanCutscenePlayer : CutscenePlayer {
    char padC0[0x1c8 - 0xc0];
    ECBase::ECDynArray<Actor*> actors;
    char pad1D8[0x22c - 0x1d8];
    ActorWithActions* henchmanActor;
    unsigned int* henchmanActions;
    Gff4::Block* henchmanActions1;
    unsigned int henchmanActions2;

};

// FUNCTION: 0x007DF120
void CutscenePlayer::ApplyHenchmanActions()
{
    HenchmanCutscenePlayer* player = static_cast<HenchmanCutscenePlayer*>(this);
    if (player->henchmanActor) {
        for (int i = player->henchmanActor->actions.size()-1; i > 0; --i) {
            if (player->henchmanActor->actions.std::vector<Actor::Action*>::operator[](i)->type == 4)
                ((ECBase::ECDynArray<unsigned int>*)&player->henchmanActor->actions)->RemoveAt(i);
        }
        for (unsigned int i = 0; i < (player->henchmanActions ? *player->henchmanActions : 0); ++i) {
            struct { Gff4::Block* block; unsigned int offset; unsigned int a, b; } image = {player->henchmanActions1, player->henchmanActions2, 0, 0};
            _WriteBarrier();
            unsigned int value = player->henchmanActions[i*2+2];
            Gff4::GenericRef ref;
            ref.block = image.block;
            ref.unkC = *(unsigned short*)&player->henchmanActions[i*2+1];
            ref.offset = image.offset;
            ref.unk8 = value;
            unsigned int reader[4];
            ref.GetStructReader(reader);
            if (reader[3]) player->henchmanActor->AddAction(reader);
        }
        for (unsigned int j = 0; j < player->actors.size(); ++j) {
            ActorWithActions* a = static_cast<ActorWithActions*>(player->actors.std::vector<Actor*>::operator[](j));
            for (int k = a->actions.size()-1; k >= 0; --k) {
                EC::Cutscene::Actor::Action* local = a->actions.std::vector<Actor::Action*>::operator[](k);
                if (local->type == 0x1c && static_cast<TargetActorAction*>(local)->targetActorId == 0xee6b2800) {
                    if (a == player->henchmanActor)
                        { EC::Cutscene::Actor::Action* removed = local; ((Core*)&a->actions)->VectorRemoveValue<void*>(&removed); }
                    else
                        static_cast<TargetActorAction*>(local)->targetActorId = player->henchmanActor->ActorId();
                }
            }
        }
    }
}
