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
    char pad4[0x1c];
};

class ActionJumpToCamera : public Action {
public:
    ~ActionJumpToCamera();
    std::wstring name;
};
}
}
}

// FUNCTION: 0x00816990
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
}
