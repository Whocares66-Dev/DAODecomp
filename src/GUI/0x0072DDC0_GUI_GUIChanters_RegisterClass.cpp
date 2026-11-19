namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIChanters : public SmartData::SmartObject {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    inline void* GetClassInfo();
    void RegisterClass();
};

GUIChanters::ClassNode GUIChanters::s_classInfo;

inline void* GUIChanters::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

// FUNCTION: 0x0072DDC0
void GUIChanters::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        if (*(int*)GUIScene::GetClassInfo() == -1) {
            SmartData::SmartObject::RegisterClass();
        }
    }
}
