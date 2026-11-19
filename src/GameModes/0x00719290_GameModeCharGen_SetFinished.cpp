// Candidate for 0x00719290 GameModeCharGen::SetFinished.

class GameModeCharGen {
public:
    int pad0[0x80 / 4];
    char pad80[6];
    bool finished;
    void SetFinished();
};

// FUNCTION: 0x00719290
void GameModeCharGen::SetFinished()
{
    finished = true;
}
