// Candidate for 0x007CD3C0 EC::Cutscene::Actor::ActionJumpToPlace::OnBind.

// The shared Actor header lacks the nested derived-class forward declaration.
// Add only that declaration; Actor's members and layout remain unchanged.
#define SnapToWalkmesh(position) SnapToWalkmesh(position); class ActionJumpToPlace
#include "EC/Cutscene/Actor/Action.h"
#undef SnapToWalkmesh

class EC::Cutscene::Actor::ActionJumpToPlace : public EC::Cutscene::Actor::Action {
public:
    virtual ~ActionJumpToPlace();
    virtual void Update(float dt, float tLocal);
    virtual void OnBind();
};

// FUNCTION: 0x007CD3C0
void EC::Cutscene::Actor::ActionJumpToPlace::OnBind()
{
    if (this->start <= 0.0f) {
        this->Update(0.0f, 0.0f);
    }
}
