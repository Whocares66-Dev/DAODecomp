namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIConversation : public SmartData::SmartObject {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    __forceinline void* GetClassInfo()
    {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    void RegisterClass();
};

GUIConversation::ClassNode GUIConversation::s_classInfo;

// FUNCTION: 0x00733870
void GUIConversation::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        if (*(int*)GUIScene::GetClassInfo() == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}

}
