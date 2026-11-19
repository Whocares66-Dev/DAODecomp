namespace Eclipse {
class GroupedInputMappings {
public:
    GroupedInputMappings(const GroupedInputMappings& other);
    GroupedInputMappings* Clone();
    char pad0[0xe8];
};
}

// FUNCTION: 0x008952A0
Eclipse::GroupedInputMappings* Eclipse::GroupedInputMappings::Clone()
{
    return new GroupedInputMappings(*this);
}
