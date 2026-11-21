#include <intrin.h>
#pragma intrinsic(_WriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first+n);
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
    void RemoveAt(unsigned int index);
};
}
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
namespace EC { namespace Cutscene {
class Actor {
public:
    class Action {
    public:
        int pad0[3];
        unsigned char type;
        char padD[0x28-0xd];
        unsigned int targetActorId;
    };
    int pad0[0x1c/4];
    unsigned int actorId;
    int pad20[(0x518-0x20)/4];
    ECBase::ECDynArray<Action*> actions;
    void* AddAction(void* reader);
};
}}
class CutscenePlayer {
public:
    int pad0[0x1c8/4];
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;
    int pad1[(0x22c-0x1d8)/4];
    EC::Cutscene::Actor* henchmanActor;
    unsigned int* henchmanActions;
    Gff4::Block* henchmanActions1;
    unsigned int henchmanActions2;
    void ApplyHenchmanActions();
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
            EC::Cutscene::Actor* a = actors[j];
            for (int k = a->actions.size()-1; k >= 0; --k) {
                EC::Cutscene::Actor::Action* local = a->actions[k];
                if (local->type == 0x1c && local->targetActorId == 0xee6b2800) {
                    if (a == henchmanActor)
                        { EC::Cutscene::Actor::Action* removed = local; ((Core*)&a->actions)->VectorRemoveValue<void*>(&removed); }
                    else
                        local->targetActorId = henchmanActor->actorId;
                }
            }
        }
    }
}
