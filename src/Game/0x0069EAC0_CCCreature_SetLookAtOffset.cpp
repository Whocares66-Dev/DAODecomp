// Candidate for 0x0069EAC0 CCCreature::SetLookAtOffset.

class LookAt {
public:
    void SetNeutralOffset(float yaw, float pitch);
};

class CCCreature {
public:
    LookAt* GetLookAt();
    void SetLookAtOffset(float yaw, float pitch);
};

// FUNCTION: 0x0069EAC0
void CCCreature::SetLookAtOffset(float yaw, float pitch)
{
    GetLookAt()->SetNeutralOffset(yaw, pitch);
}
