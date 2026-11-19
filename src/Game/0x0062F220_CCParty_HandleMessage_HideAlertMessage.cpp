// Candidate for 0x0062F220 CCParty::HandleMessage_HideAlertMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Notifications {
public:
    void RemoveByType(int type);
};

struct AlertMessage {
    int pad0;
    int unk4;
};

class CCParty {
public:
    int pad0[0x330 / 4];
    Notifications notifications;
    bool HandleMessage_HideAlertMessage(AlertMessage* message);
};

// FUNCTION: 0x0062F220
bool CCParty::HandleMessage_HideAlertMessage(AlertMessage* message)
{
    this->notifications.RemoveByType(message->unk4);
    return true;
}
