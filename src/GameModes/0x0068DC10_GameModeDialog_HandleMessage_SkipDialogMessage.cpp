#include "GameModeDialog.h"
#include "Conversation.h"
#include "CutscenePlayer.h"
#include "LocString.h"

typedef LocString (Conversation::*GetLineLocStringVal)(unsigned int);

// FUNCTION: 0x0068DC10
bool GameModeDialog::HandleMessage_SkipDialogMessage(const ::SkipDialogMessage& message)
{
    if (finished || !(inputLockout <= 0.0f)) return false;
    skipped = true;
    if (!lineSkippedOnce) {
        Conversation* conv = conversation;
        lineSkippedOnce = true;
        if (conv && (unsigned int)shownLine < (unsigned int)conv->GetLineCount()) ++skippedCount;
    }
    if (lineCutscene && lineCutscene->state == 3) {
        if (lineCutscene->SeekToNextSkipMarker()) return true;
        lineCutscene->skipped = true;
    }
    if (lineTimer >= 0.0f) {
        int line = npcLine;
        Conversation* conv = conversation;
        lineTimer = -1.0f;
        conv->OfferReplies(line);
    }
    ECBase::ECDynArray<int>* replies = reinterpret_cast<ECBase::ECDynArray<int>*>(&offeredReplies);
    bool take = replies->size() &&
        (*(int*)replies->At(0) == -1 ||
         ((int*)(conversation->*reinterpret_cast<GetLineLocStringVal>(&Conversation::GetLineLocString))(*(int*)replies->At(0)).GetText())[5] == 0);
    if (take) return TakeReply(0);
    skipped = false;
    return false;
}
