// Candidate for 0x0069EAF0 CCCreature::UpdateLookAt.

class LookAt {
public:
    void Update(float dt);
};

class CCCreature {
public:
    int pad0[0x76C / 4];
    bool lookAtEnabled;                  // 0x76C
    LookAt* GetLookAt();
    void UpdateLookAt(float dt);
};

// FUNCTION: 0x0069EAF0
void CCCreature::UpdateLookAt(float dt)
{
    if (lookAtEnabled)
    {
        if (GetLookAt())
        {
            GetLookAt()->Update(dt);
        }
    }
}
