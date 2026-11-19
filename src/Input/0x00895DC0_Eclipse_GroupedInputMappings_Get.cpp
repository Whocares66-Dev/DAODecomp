namespace Eclipse {
class GroupedInputMappings {
public:
    GroupedInputMappings();
    GroupedInputMappings(const GroupedInputMappings& other);
    GroupedInputMappings* Clone();
    static void* StaticClassInfo();
    static GroupedInputMappings* Get();
    static struct ClassInfo s_classInfo;
    char pad0[0xe8];
};
}

extern Eclipse::GroupedInputMappings* g_groupedInputMappings;

// FUNCTION: 0x00895DC0
Eclipse::GroupedInputMappings* Eclipse::GroupedInputMappings::Get()
{
    if (g_groupedInputMappings == 0) {
        g_groupedInputMappings = new GroupedInputMappings();
    }
    return g_groupedInputMappings;
}
