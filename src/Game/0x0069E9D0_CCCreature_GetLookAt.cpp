// Candidate for 0x0069E9D0 CCCreature::GetLookAt.

class CCCreature;

class LookAt {
public:
    LookAt(CCCreature* creature);
    int pad0[0x170 / 4];
};

class CCCreature {
public:
    int pad0[0x768 / 4];
    LookAt* lookAt;  // 0x768
    LookAt* GetLookAt();
};

// FUNCTION: 0x0069E9D0
LookAt* CCCreature::GetLookAt()
{
    if (lookAt == 0)
    {
        lookAt = new LookAt(this);
    }
    return lookAt;
}
