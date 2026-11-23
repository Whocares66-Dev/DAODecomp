#include "EC/Cutscene/Actor/Action.h"

template<> std::wstring::~basic_string();

namespace EC {
namespace Cutscene {
class __declspec(novtable) Actor::ActionJumpToCamera : public Actor::Action {
public:
    ~ActionJumpToCamera();

};
}
}

// FUNCTION: 0x007D5280
EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera()
{
    // This legacy destruction helper uses the string at offset 0x1c.
    reinterpret_cast<std::wstring*>(reinterpret_cast<char*>(this) + 0x1c)->~basic_string();
}
