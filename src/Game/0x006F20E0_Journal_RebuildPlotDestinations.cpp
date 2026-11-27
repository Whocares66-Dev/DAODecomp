#include "Journal.h"
#include "Map.h"
#include "PlotTip.h"
#include "PlotManager.h"
#include "LocString.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "CCObject.h"

extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

static __forceinline unsigned ObjectIdOf(CCObject* object)
{
    return object->CGameObject_data.Get();
}

// FUNCTION: 0x006F20E0
void Journal::RebuildPlotDestinations()
{
    ECBase::ECDynArray<PlotTip*>* tips = plotDestinations.GetValueAddress();
    tips->DestroyAll(false);
    if (g_ClientOptions->attrA8.Get()) {
        ECBase::ECString activeName = GetActivePlotName();
        PlotManager* plots = 0;
        CCParty* party = g_clientExoApp->GetParty();
        if (party)
            plots = party->plotManager;
        CCPlayer* player = g_clientExoApp->player;
        if (player && plots) {
            unsigned area = player->GetControlledCreatureAreaId();
            typedef Map<PlotDestinationMap::Key, PlotDestinationMap::Value>::Iterator Iterator;
            Iterator cursor((Iterator::UninitTag()));
            const PlotDestinationMap::Map& tree = plotDestinationMap.map;
            if (!tree.empty()) {
                cursor.it = plotDestinationMap.map.begin();
                cursor.valid = true;
            } else {
                cursor.valid = false;
            }
            while (cursor.valid) {
                PlotDestinationMap::Map::iterator it = cursor.it;
                const ECBase::ECString& tag = cursor.valid ? it->first : plotDestinationMap.defaultKey;
                PlotDestinationMap::Value& guids = cursor.valid ? it->second : plotDestinationMap.defaultValue;
                ECBase::ECString text;
                bool active = false;
                for (unsigned i = 0; i < guids.size(); ++i) {
                    ECBase::ECString resRef = plots->GetRootPlotResRef(&guids[i]);
                    if (i == 0)
                        text = *plots->GetRootPlotName(&guids[i]).GetText();
                    if (resRef == activeName) {
                        text = *plots->GetRootPlotName(&guids[i]).GetText();
                        active = true;
                        break;
                    }
                }
                for (int index = 0; ; ++index) {
                    unsigned id = g_clientExoApp->GetModule()->ForScript_GetObjectByTag(const_cast<ECBase::ECString*>(&tag), index);
                    if (id == ~0u)
                        break;
                    CCObject* object = g_clientExoApp->GetObjectById(id);
                    if (object) {
                        object->SetPlotDestination(true);
                        if ((unsigned char)object->IsActive() && object->areaId == area)
                            tips->push_back(new PlotTip(&text, ObjectIdOf(object), active));
                    }
                }
                if (cursor.valid) {
                    ++cursor.it;
                    if (cursor.it == tree.end())
                        cursor.valid = false;
                }
            }
        }
    }
    plotDestinations.NotifyObservers();
}
