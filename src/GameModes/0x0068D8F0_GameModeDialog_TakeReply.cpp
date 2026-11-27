#include "GameModeDialog.h"
#include "AnimBase.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "Conversation.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Journal.h"
#include "Stub.h"

// FUNCTION: 0x0068D8F0
bool GameModeDialog::TakeReply(int index)
{
    if (!lineSkippedOnce)
        ++watchedCount;
    if (!lineHasCut && speakerId != -1) {
        CGameObject* gameObject = g_clientExoApp->GetGameObjectById(speakerId);
        if (gameObject) {
            CCObject* speaker = reinterpret_cast<CCObject*>(gameObject->vf18());
            if (speaker) {
                static_cast<SEffectsHolder*>(speaker)->GetAnimation()->StopVoice(true, skipped);
                if (revertAnim)
                    speaker->Play(1, 1.0f, -2.0f, 1);
            }
        }
    }
    if (offeredReplies.InlineSize() > static_cast<unsigned>(index)) {
        if (offeredReplies[index] == -1) {
            if (Stub::ReturnFalse())
                ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\GameModeDialog.cpp", 0x307, 0x2b,
                           L"RESREF: %ls CHOSE: %ls", conversation->GetResRef().c_str(), L"");
        } else {
            if (Stub::ReturnFalse()) {
                ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\GameModeDialog.cpp", 0x310, 0x2b,
                           L"RESREF: %ls CHOSE: %ls", conversation->GetResRef().c_str(),
                           conversation->GetLineLocString(*static_cast<int*>(offeredReplies.At(index))).GetText()->c_str());
            }
            LocString line = conversation->GetLineLocString(offeredReplies[index]);
            if (line.GetText()->size() > 0)
                g_clientExoApp->GetJournal()->AddPlayerConversationLine(line.stringId);
        }
        if (!conversation->Advance(offeredReplies[index])) {
            MarkFinished();
            return false;
        }
        return true;
    }
    return false;
}
