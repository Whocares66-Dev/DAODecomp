// Candidate for 0x007CD3C0 EC::Cutscene::Actor::ActionJumpToPlace::OnBind.

#include "EC/Cutscene/Actor/Action.h"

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
