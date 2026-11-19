// Candidate for 0x0062EA80 PartyMemberRecord::PartyMemberRecord.

class PartyMemberRecord {
public:
    unsigned int creatureId;
    int unk4;
    int unk8;
    float unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int pad20[2];

    PartyMemberRecord(unsigned int ownerId);
};

// FUNCTION: 0x0062EA80
PartyMemberRecord::PartyMemberRecord(unsigned int ownerId)
{
    unkC = 0.0f;
    creatureId = ownerId;
    unk4 = 0;
    unk8 = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
}
