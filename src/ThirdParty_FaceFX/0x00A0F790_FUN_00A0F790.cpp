namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    ~Action();
    char pad4[0x10];
};

class ActionJumpToCamera : public Action {
public:
    ~ActionJumpToCamera();
    std::wstring name;
};
}
}
}

// FUNCTION: 0x00A0F790
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
}
