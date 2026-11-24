#include "ECBase/ECString.h"
#include "Messages/PostedMessage.h"
namespace Messages {
PostedMessage __cdecl FromCallbackText(const ECBase::ECString& text);
bool Send(void* message, void* receiver);
}
class GuiFSCommand { public: static void SendMessage(int, const char*); };
// FUNCTION: 0x0051B5E0
void GuiFSCommand::SendMessage(int unused, const char* text) {
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    if (m.unk0 && m.unk4) Messages::Send(m.unk4, (void*)m.unk0);
}
