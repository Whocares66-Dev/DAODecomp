#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "PartyBackpackChangedMessage.h"
#include "ECBase/ECString.h"
#include "Messages/PostedMessage.h"
#include <deque>
// out of line in the exe
template<> void std::deque<Messages::PostedMessage>::push_back(const Messages::PostedMessage&);
namespace Messages { PostedMessage __cdecl FromCallbackText(const ECBase::ECString& text); }
class GuiFSCommand { public: static void PostMessage(int, const char*); };
// FUNCTION: 0x0051B680
void GuiFSCommand::PostMessage(int unused, const char* text) {
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    reinterpret_cast<std::deque<Messages::PostedMessage>*>(MessageRegistry::Get())->push_back(m);
}
