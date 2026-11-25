#include "Conversation.h"
#include "CutscenePlayer.h"
class SmartData {
public:
    class Attribute {
    public:
        unsigned int Get();
    };
};



// FUNCTION: 0x007CF390
void CutscenePlayer::BindObject(CCObject* object)
{
    Conversation* c = conversation;
    if (c != 0) {
        unsigned int objectId = reinterpret_cast<SmartData::Attribute*>((char*)object + 4)->Get();
        c->BindParticipant(objectId);
        return;
    }
    Conversation::BindObjectForScene(object);
}
