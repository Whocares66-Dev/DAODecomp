class EventSet {
public:
    void FUN_00600E40(int* out, int* key);
    void FUN_006010C0(int* key);
};

class CCModule {
public:
    char pad0[0x178];
    EventSet disabledEvents;
    void SetEventEnabled(int eventId, int bEnable);
};

// FUNCTION: 0x00601610
void CCModule::SetEventEnabled(int eventId, int bEnable)
{
    int local_c[3];

    if (bEnable == 0) {
        disabledEvents.FUN_00600E40(local_c, &eventId);
        return;
    }
    disabledEvents.FUN_006010C0(&eventId);
}
