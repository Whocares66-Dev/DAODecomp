// Candidate for 0x006A00B0 CCCreature::OnCommandStarted.

class SyncAlign {
public:
    void SetRate(float rate);
    int pad[0x10 / 4];
};

class CCCreature {
public:
    int pad0[0x744 / 4];
    SyncAlign syncAlign;  // 0x744
    void OnCommandStarted(int commandType);
};

// FUNCTION: 0x006A00B0
void CCCreature::OnCommandStarted(int commandType)
{
    if (commandType != 0x20) {
        syncAlign.SetRate(0.0f);
    }
}
