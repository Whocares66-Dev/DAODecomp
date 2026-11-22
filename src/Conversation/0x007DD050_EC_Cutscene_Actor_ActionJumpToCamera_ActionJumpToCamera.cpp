// Match the nested declaration used by the companion constructor.
#define SnapToWalkmesh(position) SnapToWalkmesh(position); class ActionJumpToCamera
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#undef SnapToWalkmesh

namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace EC {
namespace Cutscene {
class __declspec(novtable) Actor::ActionJumpToCamera : public Actor::Action {
public:
    ~ActionJumpToCamera();
    virtual void Update(float dt, float tLocal);
    std::wstring name;
};
}
}

// FUNCTION: 0x007DD050
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
}
