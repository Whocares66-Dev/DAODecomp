#include <CCParty.h>
#include <CCCreature.h>
#include <CClientExoApp.h>
#include <PartyMemberRecord.h>
#include <LodManager.h>

extern LodManager g_lodManager;

// Same-TU body of 0x0062EA80 (canonical definition in PartyMemberRecord.cpp).
inline __declspec(noinline) PartyMemberRecord::PartyMemberRecord(unsigned int ownerId)
{
    unkC = 0.0f;
    creatureId = ownerId;
    unk4 = 0;
    unk8 = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
}

// InsertAt's body visible in this unit (as VectorContains' and push_back's are):
// VC8 then knows none of them writes through the id it is passed by address, so
// Add keeps id in ebp across those calls and reloads it from its own argument
// slot after the sorted-insert loop has used ebp for the index.
template <class T> void ECBase::ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}

// FUNCTION: 0x00637560
int CCParty::Add(unsigned int id)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature == 0)
        return 0;
    if (activePartyIds.VectorContains(id) || nonPartyFollowerIds.VectorContains(id))
        return 0;
    creature->playerId = owningPlayerId;
    creature->ForScript_SetGroupId(joinGroupId);

    // Companions join sorted by charType; the leader and charType 1 go first.
    unsigned char charType = creature->charType;
    bool added = false;
    if (charType != 1 && id != leader.Get())
    {
        if (charType == 0)
        {
            activePartyIds.push_back(id);
            added = true;
        }
        else
        {
            for (unsigned int i = 0; i < activePartyIds.size(); ++i)
            {
                CClientExoApp *app = g_clientExoApp;
                unsigned int *member = (unsigned int *)activePartyIds.At(i);
                CCCreature *other = app->GetCreatureById(*member);
                if (other != 0 && charType < other->charType)
                {
                    activePartyIds.InsertAt(id, i);
                    added = true;
                    break;
                }
            }
        }
    }
    else
    {
        activePartyIds.InsertAt(id, 0);
        added = true;
    }
    if (!added)
        activePartyIds.push_back(id);

    unsigned int count = activePartyIds.Count();
    if (count == 1)
    {
        leader.Set(id);
        SetSelection(id, 0, count);
    }

    for (unsigned int i = 0; i < memberRecords.size(); ++i)
    {
        if ((*memberRecords.GetOrDefault(i))->creatureId == creature->CGameObject_data.Get())
            goto haveRecord;
    }
    memberRecords.push_back(new PartyMemberRecord(creature->CGameObject_data.Get()));
haveRecord:
    creature->UpdateAILevel();
    creature->lodClass = 0;
    if (!creature->IsActive())
        creature->SetActive(true);
    g_lodManager.bandPassTimer = -1.0f;
    creature->UpdatePortrait();
    creature->CreateOffscreenIndicatorFloaty();
    creature->UpdatePlotMarker();
    RebuildSelectedCreatures();
    UpdateSurvival();
    vf64();
    return 1;
}
