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
class GUIScene
{
  public:
    static void *GetClassInfo();
};

class GUILoading : public SmartData::SmartObject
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

// FUNCTION: 0x00728650
void GUILoading::RegisterClass()
{
    GetClassInfo();
    if (s_classInfo.unk0 == -1)
    {
        int *p = (int *)GUIScene::GetClassInfo();
        if (*p == -1)
        {
            SmartData::SmartObject::RegisterClass();
            return;
        }
    }
}
} // namespace GUI
