// Candidate for 0x006B9DD0 CCCreature::RegisterHandler_PlaySoundSetEntryMessage.

#pragma pointers_to_members(best_case)
class PlaySoundSetEntryMessage;
class CCCreature;

class MessageRegistry {
public:
    void Register(void* parent, void* classInfo, void* handler);
};

namespace Messages {

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage : public Message {
public:
    struct GetType {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};

namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*fn)(const M&);
    MemberFunctionMessageHandler() : fn(F) {}
};
}
}

class PlaySoundSetEntryMessage : public Messages::GameMessage {
public:
    struct GetType {
        static int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

class CGameObjectStub {
public:
    virtual void vf0();
};
class ItemPossessorStub {
public:
    virtual void vf0();
};

class __multiple_inheritance CCCreature : public CGameObjectStub, public ItemPossessorStub {
public:
    static void* StaticClassInfo();
    bool HandleMessage_PlaySoundSetEntryMessage(const PlaySoundSetEntryMessage& msg);
    void RegisterHandler_PlaySoundSetEntryMessage();
};

// FUNCTION: 0x006B9DD0
void CCCreature::RegisterHandler_PlaySoundSetEntryMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCCreature, PlaySoundSetEntryMessage, &CCCreature::HandleMessage_PlaySoundSetEntryMessage>* handler =
        new Messages::Private::MemberFunctionMessageHandler<CCCreature, PlaySoundSetEntryMessage, &CCCreature::HandleMessage_PlaySoundSetEntryMessage>();
    if ((PlaySoundSetEntryMessage::GetType::s_guard & 1) == 0)
    {
        PlaySoundSetEntryMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PlaySoundSetEntryMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(CCCreature::StaticClassInfo(), &PlaySoundSetEntryMessage::s_classInfo, handler);
}
