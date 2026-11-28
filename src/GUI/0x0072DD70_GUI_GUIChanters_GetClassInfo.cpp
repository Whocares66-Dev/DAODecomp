// Candidate for 0x0072DD70 GUI::GUIChanters::GetClassInfo.

class GUIScene
{
  public:
    static void *GetClassInfo();
};

class GUIChanters
{
  public:
    struct ClassNode
    {
        int unk0;
        void *parent;
    };
    static ClassNode s_classInfo;
    void *GetClassInfo();
};

GUIChanters::ClassNode GUIChanters::s_classInfo;

// FUNCTION: 0x0072DD70
void *GUIChanters::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
