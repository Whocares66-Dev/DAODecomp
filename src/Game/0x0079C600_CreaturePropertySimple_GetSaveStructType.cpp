class CreaturePropertySimple {
public:
    static int s_saveTemplate;
    int GetSaveStructType();
};
// FUNCTION: 0x0079C600
int CreaturePropertySimple::GetSaveStructType()
{
    return s_saveTemplate;
}
