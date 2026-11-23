#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)

template<> std::wstring::~basic_string();

class __declspec(novtable) EC::Cutscene::Actor::ActionJumpToCamera : public EC::Cutscene::Actor::Action {
public:
    ~ActionJumpToCamera();
    // This folded cleanup uses a string at offset 0x10 in its input object.
};

// FUNCTION: 0x00A0F790
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
    reinterpret_cast<std::wstring*>(reinterpret_cast<char*>(this) + 0x10)->~basic_string();
}
