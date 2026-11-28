// Candidate for 0x0072E370 GUI::GUIDeath::GetClassInfo.

namespace GUI
{

class GUIScene
{
  public:
    static void *GetClassInfo();
};

class GUIDeath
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

GUIDeath::ClassNode GUIDeath::s_classInfo;

// FUNCTION: 0x0072E370
void *GUIDeath::GetClassInfo()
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
