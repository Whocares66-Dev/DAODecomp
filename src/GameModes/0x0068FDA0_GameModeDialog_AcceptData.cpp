#include "CutscenePlayer.h"
#include "GameModeDialog.h"


namespace ECMemory {
void __cdecl Free(void* p);
}

#include "Conversation.h"



struct AcceptRecord {
    int unk0;
    bool forced;
    char pad[3];
    Conversation* conv;
};

class AcceptDataSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual AcceptRecord* Query();
};


// FUNCTION: 0x0068FDA0
bool GameModeDialog::AcceptData(void* data)
{
    AcceptDataSource* src = (AcceptDataSource*)data;
    AcceptRecord* r = src->Query();
    if (r == 0) {
        src->Slot0();
        return false;
    }
    Conversation* c = r->conv;
    pendingConversation = c;
    if (c != 0) {
        forced = r->forced;
        if (!c->Start() && !forced) {
            pendingConversation->PlayStartLine();
            ResetConversationState();
            CutscenePlayer* p = lineCutscene;
            if (p != 0) {
                p->~CutscenePlayer();
                ECMemory::Free(p);
                lineCutscene = 0;
            }
            pendingConversation = 0;
            finished = true;
            return false;
        }
        return true;
    }
    return false;
}
