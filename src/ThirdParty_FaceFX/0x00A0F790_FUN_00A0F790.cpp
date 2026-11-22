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

class __declspec(novtable) EC::Cutscene::Actor::ActionJumpToCamera : public EC::Cutscene::Actor::Action {
public:
    ~ActionJumpToCamera();
    // This folded cleanup uses a string at offset 0x10 in its input object.
};

// FUNCTION: 0x00A0F790
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
    reinterpret_cast<std::wstring*>(reinterpret_cast<char*>(this) + 0x10)->~wstring();
}

