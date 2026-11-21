#include <new>
#include "SavePresetMessage.h"  // verified class header (tools/adopt.py)

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace Messages {



namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {
        union { bool (C::*m)(const M&); void* v; } u;
        u.m = F;
        PMF p;
        p.fn = u.v;
        p.adj = 0;
        pm = p;
    }
    virtual ~MemberFunctionMessageHandler() {}
    int unk4;
    struct PMF { void* fn; int adj; };
    PMF pm;
};
}
}



class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

namespace SmartData {
class SmartObject {
public:
};
}

class PartyTactics : public SmartData::SmartObject {
public:
    bool HandleMessage_SavePresetMessage(const SavePresetMessage& message);
    void RegisterHandler_SavePresetMessage();
    static void* StaticClassInfo();
};

// FUNCTION: 0x007AE8D0
void PartyTactics::RegisterHandler_SavePresetMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SavePresetMessage, &PartyTactics::HandleMessage_SavePresetMessage> Handler;
    Handler* h = new Handler();
    if ((SavePresetMessage::GetType::s_guard & 1) == 0) {
        SavePresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SavePresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(PartyTactics::StaticClassInfo(), &SavePresetMessage::s_classInfo, h);
}
