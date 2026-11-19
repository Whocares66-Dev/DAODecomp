// Candidate for 0x0068CC00 GameModeDialogData::FreeContents.

struct Conversation {
    ~Conversation();
};

struct ECMemory {
    static void operator_delete(void* p);
};

class GameModeDialogData {
public:
    int pad0[2];
    Conversation* conversation;
    void FreeContents();
};

// FUNCTION: 0x0068CC00
void GameModeDialogData::FreeContents()
{
    Conversation* c = this->conversation;
    if (c != 0) {
        c->~Conversation();
        ECMemory::operator_delete(c);
        this->conversation = 0;
    }
}
