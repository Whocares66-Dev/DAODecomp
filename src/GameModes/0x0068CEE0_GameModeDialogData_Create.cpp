// Candidate for 0x0068CEE0 GameModeDialogData::Create.

void* operator_new(unsigned int size);

class Conversation {
public:
    Conversation();
    bool Open(unsigned int ownerId, unsigned int otherId, void* dlgName);
    char pad0[0xa0];
};

class GameModeDialogData {
public:
    GameModeDialogData(Conversation* c, unsigned char f) : force(f), conversation(c) {}
    virtual void FreeContents();
    virtual ~GameModeDialogData();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    static void* Create(unsigned int ownerId, unsigned int targetId, void* name, unsigned char force);
    unsigned char force;
    Conversation* conversation;
};

// FUNCTION: 0x0068CEE0
void* GameModeDialogData::Create(unsigned int ownerId, unsigned int targetId, void* name, unsigned char force)
{
    Conversation* c = new Conversation();
    if (c != 0) {
        if (c->Open(ownerId, targetId, name)) {
            void* mem = operator_new(0xc);
            if (mem != 0) {
                GameModeDialogData* d = (GameModeDialogData*)mem;
                d->GameModeDialogData::GameModeDialogData(c, force);
                return d;
            }
        }
    }
    return 0;
}
