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
    char pad4[0x28];
};

class ActionJumpToCamera : public Action {
public:
    ~ActionJumpToCamera();
    std::wstring name;
};
}
}
}

// FUNCTION: 0x007DD050
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
}
