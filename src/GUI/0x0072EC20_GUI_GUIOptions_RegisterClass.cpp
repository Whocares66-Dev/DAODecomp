namespace SmartData
{
class SmartObject
{
  public:
    void *RegisterClass();
};
} // namespace SmartData

namespace GUI
{
class GUIScene : public SmartData::SmartObject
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
    __forceinline void *GetClassInfo()
    {
        static unsigned s_guard;
        if ((s_guard & 1) == 0)
        {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    void RegisterClass();
};
} // namespace GUI

// FUNCTION: 0x0072EC20
void GUI::GUIOptions::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1)
    {
        if (*(int *)GUIScene::GetClassInfo() == -1)
        {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
