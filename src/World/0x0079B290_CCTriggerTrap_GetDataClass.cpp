class CCTriggerTrap {
public:
    static int s_saveTemplate;
    int GetDataClass();
};
// FUNCTION: 0x0079B290
int CCTriggerTrap::GetDataClass()
{
    return s_saveTemplate;
}
