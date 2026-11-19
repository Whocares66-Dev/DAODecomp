class GameMode {
public:
    static int s_timeInModes[13];
    static void ResetTimeInModes();
};

int GameMode::s_timeInModes[13];

// FUNCTION: 0x00694340
void GameMode::ResetTimeInModes()
{
    for (int i = 0; i < 13; ++i) {
        s_timeInModes[i] = 0;
    }
}
