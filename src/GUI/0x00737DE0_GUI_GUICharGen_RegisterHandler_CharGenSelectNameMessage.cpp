#include "GUI/IPaperdollLister.h"
#include "CharGenSelectNameMessage.h"
// The registry's legacy send facade shares its name with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The receiver lists supply callback declarations. Registration also uses the GUI layout.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};

class GUICharGenBase : public GUICharGenBaseCallbacks {
public:
    virtual ~GUICharGenBase();
    struct GetClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister, public GUICharGenCallbacks {
public:
    virtual ~GUICharGen();
    virtual void OnPaperdollChanged();
    struct GetClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CharGenSelectNameMessage(const CharGenSelectNameMessage&);
    void RegisterHandler_CharGenSelectNameMessage();
};
}

extern unsigned int DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    CharGenSelectNameMessage, &GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage> Handler;
typedef bool (GUI::GUICharGen::*Method)(const CharGenSelectNameMessage&);

__forceinline Handler* ConstructHandler(void* storage, Method method)
{
    Handler* h = new (storage) Handler();
    *reinterpret_cast<Method*>(&h->handlerFn) = method;
    return h;
}

// FUNCTION: 0x00737DE0
void GUI::GUICharGen::RegisterHandler_CharGenSelectNameMessage()
{

    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = ConstructHandler(mem, &GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage);
    } else {
        h = 0;
    }
    if (!(CharGenSelectNameMessage::GetType::s_guard & 1)) {
        CharGenSelectNameMessage::GetType::s_guard |= 1;
        if (!(DAT_00C1D264 & 1)) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectNameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GUI::GUICharGen::GetClassInfo::s_guard & 1)) {
        GUI::GUICharGen::GetClassInfo::s_guard |= 1;
        if (!(GUI::GUICharGenBase::GetClassInfo::s_guard & 1)) {
            GUI::GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUI::GUICharGenBase::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        GUI::GUICharGen::s_classInfo.parent = &GUI::GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUICharGen::s_classInfo, (unsigned int*)&CharGenSelectNameMessage::s_classInfo, (unsigned int)h);
}
