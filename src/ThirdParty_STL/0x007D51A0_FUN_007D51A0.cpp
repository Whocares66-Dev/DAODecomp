#include "VC8StringOperations.h"
#include "GUI/PrintToLogWindowMessage.h"

namespace std {
template<class T> class vector { public: int data[4]; ~vector(); };
}

// The callers use this 0x3c-byte entry, rather than a GUI message.
namespace EC { namespace Cutscene { namespace Actor {
class FollowerAniHackEntry {
public:
    std::wstring name;
    std::vector<std::wstring> first;
    std::vector<std::wstring> second;
    ~FollowerAniHackEntry();
};
} } }

// FUNCTION: 0x007D51A0
EC::Cutscene::Actor::FollowerAniHackEntry::~FollowerAniHackEntry() {}
