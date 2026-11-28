// Candidate for 0x007283C0 GUI::GUILightLoading::GetClassInfo.

namespace GUI
{

class GUIScene
{
  public:
    static void *GetClassInfo();
};

class GUILightLoading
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

GUILightLoading::ClassNode GUILightLoading::s_classInfo;

// FUNCTION: 0x007283C0
void *GUILightLoading::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

} // namespace GUI
