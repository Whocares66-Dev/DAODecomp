#include "GuiFSCommand.h"
#include "ECBase/ECString.h"
#include "Messages/PostedMessage.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "PartyBackpackChangedMessage.h"
#include <deque>

class GuiMovie {
public:
    unsigned int AddTokenObserver(ECBase::ECString* label, ECBase::ECString* tokenPath, ECBase::ECString* extra);
    void SetFSCommandReturnValue(int value);
};


struct FSValue {
    int type;
    int unk4;
    double value;
};

namespace Messages {
PostedMessage __cdecl FromCallbackText(const ECBase::ECString& text);
bool Send(void* message, void* receiver);
}

// out of line in the exe
template<> void std::deque<Messages::PostedMessage>::push_back(const Messages::PostedMessage&);
namespace Messages { PostedMessage __cdecl FromCallbackText(const ECBase::ECString& text); }

// From src/GUI/0x0051B3E0_GuiFSCommand_AddTokenObserver.cpp
// FUNCTION: 0x0051B3E0
void GuiFSCommand::AddTokenObserver(GuiMovie* movie, const char* name)
{
    ECBase::ECString whole(name);
    unsigned p = whole.find(L' ', 0);
    unsigned s = p + 1;
    unsigned q = whole.find(L' ', s);
    ECBase::ECString a = whole.CheckedSubstring(0, p);
    ECBase::ECString b = whole.CheckedSubstring(s, q - p - 1);
    ECBase::ECString c = whole.CheckedSubstring(q + 1, 0xffffffff);
    int result = movie->AddTokenObserver(&a, &c, &b);
    FSValue v;
    v.type = 3;
    v.value = (double)(unsigned)result;
    movie->SetFSCommandReturnValue((int)&v);
}

// From src/GUI/0x0051B5E0_GuiFSCommand_SendMessage.cpp
// FUNCTION: 0x0051B5E0
void GuiFSCommand::SendMessage(int unused, const char* text)
{
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    if (m.unk0 && m.unk4) Messages::Send(m.unk4, (void*)m.unk0);
}

// From src/GUI/0x0051B680_GuiFSCommand_PostMessage.cpp
// FUNCTION: 0x0051B680
void GuiFSCommand::PostMessage(int unused, const char* text)
{
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    reinterpret_cast<std::deque<Messages::PostedMessage>*>(MessageRegistry::Get())->push_back(m);
}
