namespace SmartData
{
class SmartObject
{
  public:
    void *RegisterClass();
};
} // namespace SmartData

class CCCreature : public SmartData::SmartObject
{
  public:
    static int *StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x006C13E0
void CCCreature::RegisterClass()
{
    int *p = StaticClassInfo();
    if (*p == -1)
    {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
