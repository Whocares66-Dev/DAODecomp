#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    ~wstring();
};
}

namespace EC {
namespace Cutscene {

class ActionLinkToActor : public Actor::Action {
public:
    virtual ~ActionLinkToActor();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void CollectDependencies(void* actorList);
    void Unlink();
private:
    int actorId;           // +0x28
    std::wstring name;     // +0x2c
};

// FUNCTION: 0x007D9660
ActionLinkToActor::~ActionLinkToActor()
{
    Unlink();
}

}
}
