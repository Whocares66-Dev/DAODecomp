namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUISystem {
public:
    static ClassNode s_classInfo;
    void* GetClassInfo();
};

}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

// FUNCTION: 0x00524690
void* GUI::GUISystem::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = IGUISystem::StaticClassIdPtr();
    }
    return &s_classInfo;
}
