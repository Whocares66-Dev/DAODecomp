class SmartData {
public:
    class Attribute {
    public:
        unsigned int Get();
    };
};

class Conversation {
public:
    bool BindParticipant(unsigned int objectId);
    static void BindObjectForScene(void* object);
};

class CutscenePlayer {
public:
    int pad0[0x23c / 4];
    Conversation* conversation;

    void BindObject(void* object);
};

// FUNCTION: 0x007CF390
void CutscenePlayer::BindObject(void* object)
{
    Conversation* c = conversation;
    if (c != 0) {
        unsigned int objectId = reinterpret_cast<SmartData::Attribute*>((char*)object + 4)->Get();
        c->BindParticipant(objectId);
        return;
    }
    Conversation::BindObjectForScene(object);
}
