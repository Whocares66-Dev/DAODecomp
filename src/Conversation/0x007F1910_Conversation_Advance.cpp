class ConversationFile {
public:
    unsigned int LineChildCount(unsigned int line);
    const unsigned int* LineChildren(unsigned int line);
};

class Conversation {
public:
    char pad0[0x20];
    void* dlgData;
    char pad1[0x11];
    unsigned char ambient;
    char pad2[2];
    int currentLine;
    int startLine;

    bool Advance(int reply);
    void ApplyLineActiveSwitches(int line, int phase);
    int FirstAvailableReply(unsigned int count, const unsigned int* lines);
    int FirstAvailable(unsigned int count, const unsigned int* lines);
    void MarkLineSeenInGame(int line);
    void MarkLineUsedThisConversation(int line);
    bool RunLineAction(int line);
    bool PlayLine(int line);
};

// FUNCTION: 0x007F1910
bool Conversation::Advance(int reply)
{
    for (;;) {
        if (currentLine == -1) {
            if (startLine == -1) {
                return false;
            }
            currentLine = startLine;
        }
        ApplyLineActiveSwitches(currentLine, 1);
        if (reply == -1) {
            if (ambient == 0) {
                reply = currentLine;
                goto tail;
            }
            unsigned int count = reinterpret_cast<ConversationFile*>(&dlgData)->LineChildCount(currentLine);
            const unsigned int* lines = reinterpret_cast<ConversationFile*>(&dlgData)->LineChildren(currentLine);
            int r = FirstAvailableReply(count, lines);
            if (r == -1) {
                return false;
            }
            reply = r;
            continue;
        }
        MarkLineSeenInGame(reply);
        MarkLineUsedThisConversation(reply);
        if (!RunLineAction(reply)) {
            return false;
        }
        break;
    }
tail:
    {
        unsigned int count = reinterpret_cast<ConversationFile*>(&dlgData)->LineChildCount(reply);
        const unsigned int* lines = reinterpret_cast<ConversationFile*>(&dlgData)->LineChildren(reply);
        int avail = FirstAvailable(count, lines);
        if (avail == -1) {
            return false;
        }
        return PlayLine(avail);
    }
}
