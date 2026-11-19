namespace GUI {
class ScaleformManager {
public:
    void* FindMovie(const char* name);
};
}

class GuiMovie {
public:
    int Invoke(const char* name, void* args, int a, int b);
};

extern GUI::ScaleformManager* g_scaleformManager;

class GameModeCharGen {
public:
    bool HandleMessage_CharGenGoBackMessage(void* message);

    struct HandleMessage_CharGenGoBackMessage {
        static const char s_charGenScreenName[];
    };
};

// FUNCTION: 0x007192A0
bool GameModeCharGen::HandleMessage_CharGenGoBackMessage(void* message)
{
    void* movie = g_scaleformManager->FindMovie(GameModeCharGen::HandleMessage_CharGenGoBackMessage::s_charGenScreenName);
    if (movie != 0) {
        int args[4];
        args[0] = 0;
        ((GuiMovie*)movie)->Invoke("CharGen.GoBack", args, 0, 0);
    }
    return true;
}
