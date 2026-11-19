class Commands {
public:
    int EndShared();
    int EquipItemEnd();
};
// FUNCTION: 0x00746E70
int Commands::EquipItemEnd()
{
    return EndShared();
}
