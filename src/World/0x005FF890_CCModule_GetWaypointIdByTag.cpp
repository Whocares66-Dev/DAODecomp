// Candidate for 0x005FF890 CCModule::GetWaypointIdByTag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern unsigned char DAT_00B59402;

class CCModule {
public:
    int GetObjectIdByTag(void* tag, unsigned int objectType, unsigned int skip);
    int GetWaypointIdByTag(void* tag);
};

// FUNCTION: 0x005FF890
int CCModule::GetWaypointIdByTag(void* tag) {
    return GetObjectIdByTag(tag, DAT_00B59402, 0);
}
