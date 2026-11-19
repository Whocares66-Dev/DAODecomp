class CreaturePropertyDepletable {
public:
    static int s_saveTemplate;
    int GetSaveStructType();
};
// FUNCTION: 0x0079C7C0
int CreaturePropertyDepletable::GetSaveStructType()
{
    return s_saveTemplate;
}
