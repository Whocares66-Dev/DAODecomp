class CreaturePropertyAttribute {
public:
    static int s_saveTemplate;
    int GetSaveStructType();
};
// FUNCTION: 0x00795A50
int CreaturePropertyAttribute::GetSaveStructType()
{
    return s_saveTemplate;
}
