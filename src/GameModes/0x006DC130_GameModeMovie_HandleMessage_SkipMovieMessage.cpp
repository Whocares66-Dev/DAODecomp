// Candidate for 0x006DC130 GameModeMovie::HandleMessage_SkipMovieMessage.

class Stub {
public:
    char GetByte_0xC();
};

class ClientOptions {
public:
    int pad0[0x540 / 4];
    Stub options540;
};

extern ClientOptions* g_ClientOptions;

class GameModeMovie {
public:
    void Finish();
    bool HandleMessage_SkipMovieMessage(void* msg);
};

// FUNCTION: 0x006DC130
bool GameModeMovie::HandleMessage_SkipMovieMessage(void* msg)
{
    if (g_ClientOptions->options540.GetByte_0xC() == 0) {
        Finish();
    }
    return true;
}
