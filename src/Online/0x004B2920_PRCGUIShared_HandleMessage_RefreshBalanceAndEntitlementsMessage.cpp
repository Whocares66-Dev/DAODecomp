// Candidate for 0x004B2920 PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage.

class DADM;
class OnlineFeatures {
public:
    char pad0[0xdd];
    unsigned char flagDD;
    char pad1[0x6d20 - 0xde];
    OnlineFeatures* unk6d20;
    void RequestWalletBalance();
};

class DADM {
public:
    void RequestEntitlementRefresh();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class PRCGUIShared {
public:
    static bool __stdcall HandleMessage_RefreshBalanceAndEntitlementsMessage(void* message);
};

// FUNCTION: 0x004B2920
bool __stdcall PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage(void* message)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        if (of->flagDD != 0) {
            of = EclipseGame::Get()->GetOnlineFeatures();
            if (of->unk6d20 != 0) {
                of->unk6d20->RequestWalletBalance();
            }
            of = EclipseGame::Get()->GetOnlineFeatures();
            DADM* d = (DADM*)((char*)of + 0x6d2c);
            if (d != 0) {
                d->RequestEntitlementRefresh();
            }
            return true;
        }
    }
    return false;
}
