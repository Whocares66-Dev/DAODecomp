// Preserve automatic member cleanup with the shared array declaration.
#define Resize(count) Resize(count); ~WStringArray() { Clear(); }
#include "WStringArray.h"  // verified class header (tools/adopt.py)
#undef Resize

#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)

namespace Core {
struct PointerArray {
    int pad[2];
    void Free() throw();
    ~PointerArray() throw() { Free(); }
};
}

class EC::Cutscene::Actor::ActionPlayAnimation : public EC::Cutscene::Actor::Action {
public:
    virtual ~ActionPlayAnimation();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    std::wstring name28;
    std::wstring name44;
    char pad2[0x70 - 0x60];
    Core::PointerArray arr70;
    WStringArray arr78;
};

// FUNCTION: 0x007D95C0
EC::Cutscene::Actor::ActionPlayAnimation::~ActionPlayAnimation()
{
    Actor* a = actor;
    a->RemoveAnimation(&a->player->blendtreeName, &name28);

}
