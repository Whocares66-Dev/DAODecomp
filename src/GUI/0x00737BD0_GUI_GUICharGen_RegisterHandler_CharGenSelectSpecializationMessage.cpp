#include "GUI/IPaperdollLister.h"
#include "CharGenSelectSpecializationMessage.h"
#include "MessageRegistry.h"
// Receiver declarations in the shared template header contain callback overloads only.
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern unsigned DAT_00C36A4C;
extern unsigned DAT_00C1D264;
inline Messages::Private::MessageHandler::MessageHandler() {}

#include "GUI/GUIScene.h"
namespace GUI {


class GUICharGenBase : public GUIScene {
public:
    struct StaticClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};



class __multiple_inheritance GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    struct StaticClassInfo {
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
    void* mem = ::operator new(0x10);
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
    if ((GUICharGen::StaticClassInfo::s_guard & 1) == 0) {
        GUICharGen::StaticClassInfo::s_guard |= 1;
        if ((GUICharGenBase::StaticClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::StaticClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)static_cast<Messages::ClassInfo* (*)(...)>(&GUI::GUIScene::GetClassInfo)();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUICharGen::s_classInfo), reinterpret_cast<unsigned int*>(&CharGenSelectSpecializationMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
