// Candidate for 0x0073A560 GUI::GUICharGen::RegisterHandler_CharGenStartAppearanceSceneMessage.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
struct ClassNode {
    int unk0;
    void* parent;
};

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};

class GameMessage {
public:
    static MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
template<class C, class M, bool (C::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    int unk4;
    bool (C::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};



class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_CharGenStartAppearanceSceneMessage(void* msg);
    void RegisterHandler_CharGenStartAppearanceSceneMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUICharGenBase::GetClassInfo();
            s_classInfo.parent = &GUICharGenBase::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

class CharGenStartAppearanceSceneMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = Messages::GameMessage::GetType();
        }
        return &s_classInfo;
    }
};
Messages::MessageClassNode CharGenStartAppearanceSceneMessage::s_classInfo;

// FUNCTION: 0x0073A560
void GUI::GUICharGen::RegisterHandler_CharGenStartAppearanceSceneMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartAppearanceSceneMessage,
        &GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage> HandlerT;
    HandlerT* p = (HandlerT*)operator_new(0x10);
    HandlerT* h;
    if (p) {
        new (p) HandlerT();
        h = p;
    } else {
        h = 0;
    }
    CharGenStartAppearanceSceneMessage::GetType();
    GUICharGen::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUICharGen::s_classInfo, &CharGenStartAppearanceSceneMessage::s_classInfo, h);
}
