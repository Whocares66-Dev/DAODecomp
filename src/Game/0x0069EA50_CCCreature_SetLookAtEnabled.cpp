// Candidate for 0x0069EA50 CCCreature::SetLookAtEnabled.

class LookAt {
public:
    void ResetToNeutral();
};

class CCCreature {
public:
    int pad0[0x76C / 4];   // 0x000 - 0x76B
    bool lookAtEnabled;    // 0x76C
    void* GetLookAt();
    void SetLookAtEnabled(bool enabled);
};

// FUNCTION: 0x0069EA50
void CCCreature::SetLookAtEnabled(bool enabled)
{
    if (lookAtEnabled)
    {
        if (!enabled)
        {
            if (GetLookAt() != 0)
            {
                LookAt* l = (LookAt*)GetLookAt();
                l->ResetToNeutral();
            }
        }
        lookAtEnabled = enabled;
        return;
    }
    lookAtEnabled = enabled;
}
