// Candidate for 0x0062F240 CCParty::HandleMessage_HideUberAlertMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Notifications {
public:
    void HideUberAlert();
};

class CCParty {
public:
    int pad0[0x330 / 4];
    Notifications notifications;
    bool HandleMessage_HideUberAlertMessage(void* msg);
};

// FUNCTION: 0x0062F240
bool CCParty::HandleMessage_HideUberAlertMessage(void* msg)
{
    notifications.HideUberAlert();
    return true;
}
