namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo();
};

class GUIWorldMap : public GUI::GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
    static ClassNode s_classInfo;
    void RegisterClass();
};

GUIWorldMap::ClassNode GUIWorldMap::s_classInfo;
unsigned GUIWorldMap::GetClassInfo::s_guard;

// FUNCTION: 0x0072EF70
void GUIWorldMap::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
}
