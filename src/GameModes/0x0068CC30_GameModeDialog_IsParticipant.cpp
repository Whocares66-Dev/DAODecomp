// Candidate for 0x0068CC30 GameModeDialog::IsParticipant. Check: python tools/daocheck.py <this file>

#include "CutscenePlayer.h"
#include "GameModeDialog.h"
#include "Conversation.h"




// FUNCTION: 0x0068CC30
bool GameModeDialog::IsParticipant(unsigned int creatureId)
{
    if (!leaving) {
        if (conversation != 0) {
            return conversation->HasParticipant(creatureId);
        }
        if (lineCutscene != 0) {
            return lineCutscene->IsObjectBound(creatureId);
        }
    }
    return false;
}
