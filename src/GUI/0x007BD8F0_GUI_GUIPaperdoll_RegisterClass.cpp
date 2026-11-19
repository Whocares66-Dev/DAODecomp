// Candidate for 0x007BD8F0 GUI::GUIPaperdoll::RegisterClass.

namespace Messages {
class MessageReceiver {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
};
}

namespace GUI {
// keeps its own GUIPaperdoll: C2146 syntax error : missing ';' before identifier 's_classInfo'
class GUIPaperdoll {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x007BD8F0
void GUI::GUIPaperdoll::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    if (s_classInfo.unk0 == -1) {
        RegisterMessageHandlers();
        return;
    }
}
