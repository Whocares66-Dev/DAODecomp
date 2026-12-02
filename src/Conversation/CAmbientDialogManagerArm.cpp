#include "CAmbientDialogManager.h"
#include "AmbientDialogEntry.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "Conversation.h"
#include "GameModeController.h"
#include "GameModeDialog.h"
#include "LocString.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Resources.h"

#include <math.h>

inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

extern const unsigned int DAT_00AF0468;

static __forceinline float MagnitudeXYZ(const __m128 &delta)
{
    return Vector3::Magnitude(reinterpret_cast<const Vector3 &>(delta));
}

// FUNCTION: 0x006FF190
bool CAmbientDialogManager::Arm(AmbientDialogEntry *entry, int speakerId, int listenerId, int line)
{
    static const float s_triggerRange = 35.0f;
    if (g_clientExoApp->GetGameModeController()->GetGameMode() == 4 &&
        !g_clientExoApp->GetGameModeController()->currentModeObject->IsFinished())
    {
        GameModeDialog *dialog = static_cast<GameModeDialog *>(g_clientExoApp->GetGameModeController()->modes[4]);
        if (dialog->IsParticipant(speakerId))
            return false;
    }

    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *>::Cursor cursor = entries.First();
    while (cursor.second)
    {
        AmbientDialogEntry *other = entries.GetValue(cursor);
        unsigned int id = entries.GetKey(cursor);
        entries.Next(cursor);
        if (static_cast<int>(id) != entry->owner && other &&
            (speakerId == static_cast<int>(id) || other->conversation->HasParticipant(speakerId)))
        {
            if (entry->startTime > other->startTime)
                EndEntry(id, true);
            else
                return false;
        }
    }

    CCCreature *controlled = g_clientExoApp->GetControlledCreature();
    CGameObject *object = g_clientExoApp->GetGameObjectById(speakerId);
    if (!object)
        return true;
    CCObject *speaker = reinterpret_cast<CCObject *>(object->AsObject());
    if (!speaker || speaker->GetArea() != controlled->GetArea())
        return true;

    if (MagnitudeXYZ(_mm_sub_ps(controlled->position.v, speaker->position.v)) <= s_triggerRange)
    {
        entry->speaker = speakerId;
        entry->listener = listenerId;
        entry->line = line;
        LocString loc = entry->conversation->GetLineLocString(line);
        ECBase::ECString faceName = ECBase::ECString(static_cast<unsigned long>(loc.stringId), 0) + L"_m.fxe";
        entry->faceResource = Resources::FindNoWait(&faceName, DAT_00AF0468);
        if (!entry->projectLoaded)
        {
            ECBase::ECString bankName =
                ECBase::ECString(static_cast<const wchar_t *>(entry->conversation->GetVOBank())) + L".fev";
            entry->bankResource = Resources::FindNoWait(&bankName, DAT_00AF0468);
        }
        entry->armed = true;
    }
    return true;
}
