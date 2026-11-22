#include "EC/Cutscene/Actor/Action.h"
namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace EC {
namespace Cutscene {
class ActionJumpToCamera {
public:
    ~ActionJumpToCamera();
    Actor::Action action;
    char pad2C[0x24];
    std::wstring name;
};
}
}

// FUNCTION: 0x00A18E00
EC::Cutscene::ActionJumpToCamera::~ActionJumpToCamera()
{
}


