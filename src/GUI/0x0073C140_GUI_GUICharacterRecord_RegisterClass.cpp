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
    char pad0[0x9c - 4];
};

class GUICharacterRecord : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    void RegisterClass();
    char pad1[0xd8 - 0x9c];
};
}

GUI::GUICharacterRecord::ClassNode GUI::GUICharacterRecord::s_classInfo;

unsigned GUI::GUICharacterRecord::GetClassInfo::s_guard;

// FUNCTION: 0x0073C140
void GUI::GUICharacterRecord::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.unk0 == -1) {
        if (((ClassNode*)GUIScene::GetClassInfo())->unk0 == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
