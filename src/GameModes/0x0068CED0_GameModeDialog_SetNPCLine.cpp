// Candidate for 0x0068CED0 GameModeDialog::SetNPCLine. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ConversationData {
public:
    void SetTextAndHasVO(void* text, int hasVO);
};

class GameModeDialog {
public:
    int pad0[0x84 / 4];
    ConversationData conversationData;
    void SetNPCLine(void* text, int hasVO);
};

// FUNCTION: 0x0068CED0
void GameModeDialog::SetNPCLine(void* text, int hasVO)
{
    conversationData.SetTextAndHasVO(text, hasVO);
}
