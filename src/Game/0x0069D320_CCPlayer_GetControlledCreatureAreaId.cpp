// Candidate for 0x0069D320 CCPlayer::GetControlledCreatureAreaId.

class CCreature {
public:
    char pad0[0x254];
    unsigned int areaId;
};

class CCPlayer {
public:
    CCreature* GetControlledCreature();
    unsigned int GetControlledCreatureAreaId();
};

// FUNCTION: 0x0069D320
unsigned int CCPlayer::GetControlledCreatureAreaId()
{
    if (GetControlledCreature() != 0) {
        return GetControlledCreature()->areaId;
    }
    return 0xffffffff;
}
