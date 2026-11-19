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
    static ClassNode s_classInfo;
    void* GetClassInfo();
};
}

// FUNCTION: 0x007BCD10
void* GUI::GUIPaperdoll::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
}
