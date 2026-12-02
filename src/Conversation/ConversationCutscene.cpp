#include "Conversation.h"
#include "CutscenePlayer.h"
#include "Gff4/StructReader.h"

static __forceinline void FormatLineId(unsigned int id, ECBase::ECString &name)
{
    ECBase::ECString::Format(&name, L"StringID_%d.___", id);
}

// FUNCTION: 0x007F0960
CutscenePlayer *Conversation::MakeLineCutscene(int lineId)
{
    Conversation *dialogue = reinterpret_cast<Conversation *>(&dlgImage);
    CutscenePlayer *player = 0;
    ECBase::ECString resref(static_cast<const wchar_t *>(dialogue->GetLineCutResRef(lineId)));
    if (resref.size() != 0)
    {
        player = new CutscenePlayer(resref + L".cut");
    }
    else
    {
        Gff4::StructReader cut;
        dialogue->GetLineCut(&cut, lineId);
        if (cut.dataPtr != 0)
        {
            ECBase::ECString name;
            FormatLineId(dialogue->GetLineText(lineId).stringId, name);
            player = new CutscenePlayer(&cut, name);
        }
    }

    if (player != 0)
    {
        const unsigned int owner = ownerId;
        player->ownerId = owner;
        player->conversation = this;
        player->lineId = lineId;
        _mm_store_ps(&player->conversationTurnOffset.x, _mm_load_ps(&cameraTurnOffset.x));
        player->holdAtEnd = true;
        player->yieldWhileBinding = false;
        player->SetBlockingLoad(1);

        bool stage = dialogue->GetLineStageAtCurrentLocation(lineId);
        player->SetStageAtCurrentLocation(stage);
        if (stage)
        {
            unsigned int speaker = LineSpeaker(lineId);
            player->SetStageSpeaker(speaker);
            for (unsigned int i = 0; i < participants.InlineSize(); ++i)
            {
                if (participants[i].objectId != speaker && participants[i].objectId != playerId)
                {
                    ReleaseParticipant(static_cast<Participant *>(participants.At(i))->objectId);
                }
            }
        }
    }

    return player;
}
