class WorldDatabase {
public:
    static void __stdcall ReleaseObject(unsigned int obj, int flag);
    void ReleaseObjectPtr(unsigned int* slot);
};

// FUNCTION: 0x004D68B0
void WorldDatabase::ReleaseObjectPtr(unsigned int* slot)
{
    if (*slot != 0) {
        ReleaseObject(*slot, 0);
    }
    *slot = 0;
}
