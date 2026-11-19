// Candidate for 0x00698C00 CCObject::SetEventEnabled.

class EventSet {
public:
    void FUN_00600E40(int* out, int* event);
    void FUN_006010C0(int* event);
};

class CCObject {
public:
    int pad0[0xA3];
    EventSet disabledEvents;
    void SetEventEnabled(int event, int enable);
};

// FUNCTION: 0x00698C00
void CCObject::SetEventEnabled(int event, int enable)
{
    int tmp[3];
    if (enable == 0) {
        disabledEvents.FUN_00600E40(tmp, &event);
        return;
    }
    disabledEvents.FUN_006010C0(&event);
}
