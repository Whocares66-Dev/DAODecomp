namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {
class GUIScene {
public:
    static int* GetClassInfo();
};

class GUIMap : public SmartData::SmartObject {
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

GUIMap::ClassNode GUIMap::s_classInfo;

// FUNCTION: 0x0072F3B0
void GUIMap::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        int* p = GUIScene::GetClassInfo();
        if (*p == -1) {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
}
