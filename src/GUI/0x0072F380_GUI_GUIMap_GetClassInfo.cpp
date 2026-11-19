namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIMap {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

GUIMap::ClassNode GUIMap::s_classInfo;

// FUNCTION: 0x0072F380
void* GUIMap::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
}
