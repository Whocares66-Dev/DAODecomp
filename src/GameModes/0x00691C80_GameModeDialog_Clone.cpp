// Candidate for 0x00691C80 GameModeDialog::Clone.

class IntVecStandIn {
public:
    int pad[4];
};

class GameModeDialog {
public:
    int pad0[0x16c / 4];
    int speakerId;
    int ownerId;
    int shownLine;
    int pad1[(0x1a4 - 0x178) / 4];
    IntVecStandIn offeredReplies;
    bool continueWaitsForClick;
    char unk1B5;
    char unk1B6;
    char unk1B7;
    int pad2[(0x20c - 0x1b8) / 4];
    bool lineHasCut;
    char unk20D;
    char unk20E;
    char unk20F;
    int pad3[(0x2c4 - 0x210) / 4];
    float lineTimer;
    bool revertAnim;
    char unk2C9;
    char unk2CA;
    char unk2CB;
    int pad4[(0x30c - 0x2cc) / 4];
    unsigned int skippedCount;
    unsigned int watchedCount;
    int pad5[(0x320 - 0x314) / 4];

    GameModeDialog(const GameModeDialog& other);
    void* Clone();
};

// FUNCTION: 0x00691C80
void* GameModeDialog::Clone()
{
    return new GameModeDialog(*this);
}
