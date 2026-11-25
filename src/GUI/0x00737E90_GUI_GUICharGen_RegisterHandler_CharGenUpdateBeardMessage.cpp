#include "GUI/IPaperdollLister.h"
#include "CharGenUpdateBeardMessage.h"
#include "MessageRegistry.h"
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
    struct StaticClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister, public GUICharGenCallbacks {
public:
    virtual ~GUICharGen();
    virtual void OnPaperdollChanged();
    struct StaticClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CharGenUpdateBeardMessage(const CharGenUpdateBeardMessage&);
    void RegisterHandler_CharGenUpdateBeardMessage();
};
}

extern unsigned int DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}



typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    CharGenUpdateBeardMessage, &GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage> Handler;
typedef bool (GUI::GUICharGen::*Method)(const CharGenUpdateBeardMessage&);

__forceinline Handler* ConstructHandler(void* storage, Method method)
{
    Handler* h = new (storage) Handler();
    *reinterpret_cast<Method*>(&h->handlerFn) = method;
    return h;
}

// FUNCTION: 0x00737E90
void GUI::GUICharGen::RegisterHandler_CharGenUpdateBeardMessage()
{

    Handler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        h = ConstructHandler(mem, &GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage);
    } else {
        h = 0;
    }
    if (!(CharGenUpdateBeardMessage::GetType::s_guard & 1)) {
        CharGenUpdateBeardMessage::GetType::s_guard |= 1;
        if (!(DAT_00C1D264 & 1)) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenUpdateBeardMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GUI::GUICharGen::StaticClassInfo::s_guard & 1)) {
        GUI::GUICharGen::StaticClassInfo::s_guard |= 1;
        if (!(GUI::GUICharGenBase::StaticClassInfo::s_guard & 1)) {
            GUI::GUICharGenBase::StaticClassInfo::s_guard |= 1;
            GUI::GUICharGenBase::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        GUI::GUICharGen::s_classInfo.parent = &GUI::GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUICharGen::s_classInfo, (unsigned int*)&CharGenUpdateBeardMessage::s_classInfo, (unsigned int)h);
}
