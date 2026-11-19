namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIItemExamine : public SmartData::SmartObject {
public:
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
    void RegisterMessageHandlers();
};

}

// FUNCTION: 0x00720350
void GUI::GUIItemExamine::RegisterClass()
{
    GetClassInfo();
    ClassNode* p = &s_classInfo;
    if (p->unk0 == -1) {
        void* q = GUIScene::GetClassInfo();
        if (*(int*)q == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        RegisterMessageHandlers();
        return;
    }
}
