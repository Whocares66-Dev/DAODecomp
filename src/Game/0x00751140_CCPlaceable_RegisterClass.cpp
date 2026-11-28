namespace SmartData
{
class SmartObject
{
  public:
    void RegisterClass();
};
} // namespace SmartData

// keeps its own CCPlaceable: C2440 'initializing' : cannot convert from 'void
// *' to 'int *'
class CCPlaceable : public SmartData::SmartObject
{
  public:
    static int *StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00751140
void CCPlaceable::RegisterClass()
{
    int *p = StaticClassInfo();
    if (*p == -1)
    {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
