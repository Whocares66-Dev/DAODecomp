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

struct GUIBookbackClassInfo {
    int id;
    void* parent;
};

class GUIBookback : public GUI::GUIScene {
public:
    static GUIBookbackClassInfo s_classInfo;
    void RegisterClass();
    void RegisterMessageHandlers();
};
}

extern unsigned int DAT_00C3626C;

// FUNCTION: 0x00717560
void GUI::GUIBookback::RegisterClass()
{
    if (!(DAT_00C3626C & 1)) {
        DAT_00C3626C |= 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    if (s_classInfo.id == -1) {
        int* p = (int*)GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartObject::RegisterClass();
        }
        RegisterMessageHandlers();
    }
}
