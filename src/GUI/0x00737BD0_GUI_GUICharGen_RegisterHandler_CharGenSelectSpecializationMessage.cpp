#include "GUI/IPaperdollLister.h"
#include "CharGenSelectSpecializationMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// Receiver declarations in the shared template header contain callback overloads only.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen

extern unsigned DAT_00C36A4C;
extern unsigned DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene, public GUICharGenBaseCallbacks {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};



class __multiple_inheritance GUICharGen : public GUICharGenBase, public GUICharGenCallbacks, public IPaperdollLister {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    void RegisterHandler_CharGenSelectSpecializationMessage();
    bool HandleMessage_CharGenSelectSpecializationMessage(const CharGenSelectSpecializationMessage& message);
};
}

// FUNCTION: 0x00737BD0
void GUI::GUICharGen::RegisterHandler_CharGenSelectSpecializationMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGen,
        CharGenSelectSpecializationMessage, &GUICharGen::HandleMessage_CharGenSelectSpecializationMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        bool (GUICharGen::*callback)(const CharGenSelectSpecializationMessage&) =
            &GUICharGen::HandleMessage_CharGenSelectSpecializationMessage;
        Handler* created = new (mem) Handler;
        *reinterpret_cast<bool (GUICharGen::**)(const CharGenSelectSpecializationMessage&)>(&created->handlerFn) = callback;
        h = created;
    } else {
        h = 0;
    }

    if ((DAT_00C36A4C & 1) == 0) {
        DAT_00C36A4C |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectSpecializationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUICharGen::s_classInfo), reinterpret_cast<unsigned int*>(&CharGenSelectSpecializationMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
