#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)

template<> std::wstring::~basic_string();

namespace EC {
namespace Cutscene {
class __declspec(novtable) Actor::ActionJumpToCamera : public Actor::Action {
public:
    ~ActionJumpToCamera();
    virtual void Update(float dt, float tLocal);
    std::wstring name;
    char pad44[0x80 - 0x44];
};
}
}

// FUNCTION: 0x007DD050
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
}
