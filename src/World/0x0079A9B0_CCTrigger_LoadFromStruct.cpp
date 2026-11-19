// Candidate for 0x0079A9B0 CCTrigger::LoadFromStruct.

class CCTrigger {
public:
    bool LoadFromStruct(void* saveStruct);
    int LoadFromStructBaseOnly(void* saveStruct);
};

// FUNCTION: 0x0079A9B0
int CCTrigger::LoadFromStructBaseOnly(void* saveStruct)
{
    if (*(int*)saveStruct != 0) {
        LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}
