namespace GUI
{
class GUIScene
{
  public:
    static void *GetClassInfo();
};

class GUIOptions : public GUIScene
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
} // namespace GUI

GUI::GUIOptions::ClassNode GUI::GUIOptions::s_classInfo = {-1, 0};

// FUNCTION: 0x0072EB90
void *GUI::GUIOptions::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
