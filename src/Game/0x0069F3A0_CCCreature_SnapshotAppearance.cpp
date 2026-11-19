// Candidate for 0x0069F3A0 CCCreature::SnapshotAppearance.

class CAppearance {
public:
    CAppearance();
    virtual ~CAppearance();
    void CopyFrom(const void* src);
    char pad0[0x1f0 - 4];
};

class CCCreature {
public:
    char pad0[0x7B0];
    CAppearance* appearance;          // 0x7B0
    unsigned char modelBuildAllowed;  // 0x7B4
    char pad1[3];
    CAppearance* appearanceSnapshot;  // 0x7B8
    void SnapshotAppearance();
};

// FUNCTION: 0x0069F3A0
void CCCreature::SnapshotAppearance()
{
    if (appearanceSnapshot != 0)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    appearanceSnapshot = new CAppearance();
    appearanceSnapshot->CopyFrom(appearance);
}
