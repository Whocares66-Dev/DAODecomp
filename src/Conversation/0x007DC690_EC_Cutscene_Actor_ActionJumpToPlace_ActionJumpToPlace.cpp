// The shared Actor header lacks the nested derived-class forward declaration.
// Add that declaration without changing Actor's layout.
#define SnapToWalkmesh(position) SnapToWalkmesh(position); class ActionJumpToPlace
#include "EC/Cutscene/Actor/Action.h"
#undef SnapToWalkmesh

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class __declspec(novtable) EC::Cutscene::Actor::ActionJumpToPlace : public EC::Cutscene::Actor::Action {
public:
    ~ActionJumpToPlace();
    std::wstring name28;
    std::wstring name44;
};

// FUNCTION: 0x007DC690
EC::Cutscene::Actor::ActionJumpToPlace::~ActionJumpToPlace()
{
}

