// Candidate for 0x00763040 ItemLocation::RemoveItemFromItsLocation_stdcall. Check: python tools/daocheck.py <this file>

class ItemLocation {
public:
    static void* RemoveItemFromItsLocation(void* out, void* item, int count);
    static void* __stdcall RemoveItemFromItsLocation_stdcall(void* out, void* item, int count);
};

// FUNCTION: 0x00763040
void* __stdcall ItemLocation::RemoveItemFromItsLocation_stdcall(void* out, void* item, int count)
{
    void* volatile local = 0;
    RemoveItemFromItsLocation(out, item, count);
    return out;
}
