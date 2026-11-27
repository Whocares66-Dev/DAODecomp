#include "CCModule.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "ObjectTimer.h"
#include "WorldMap.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "TutorialControl.h"
#include <xmmintrin.h>

extern unsigned char DAT_00B593FA;

template<> ECBase::ECDynArray<CCModule::AreaListEntry>::ECDynArray(unsigned int);
template<> ECBase::ECDynArray<Gff4::ListReader>::ECDynArray(unsigned int);

struct __declspec(align(16)) Align16 {
    float x, y, z, w;
};

// FUNCTION: 0x00604410
CCModule::CCModule(ECBase::ECString n)
    : CGameObject(DAT_00B593FA, -1),
      CResIFO(reinterpret_cast<ResRef*>(&CResRef("CAMPAIGN"))),
      unk174(false),
      eventListeners(0),
      tagIndex(0),
      extraEventScriptNames(0),
      unk278(0),
      areaMap(-1),
      addInAreaMaps(0),
      unk30C(0, 0, 0),
      areaListReader(0, 0, 0, 0),
      unk32C(0),
      unk33C(-1),
      linkedMiniMaps(0),
      cifs(0),
      worldMap(0),
      journal(0),
      armyControl(0),
      field_0x498(0)
{
    unk468 = ::operator new(0x28);
    arrival.areaTag.Assign(L"");
    reinterpret_cast<CResRef*>(&arrival.areaResRef)->SetFromWideCString(L"");
    arrival.waypointTag.Assign(L"");
    Align16 v;
    v.x = 0.0;
    v.y = 0.0;
    v.z = 0.0;
    _mm_store_ps(reinterpret_cast<float*>(&arrival.facing), _mm_load_ps(reinterpret_cast<float*>(&v)));
    v.x = 0.0;
    v.y = 0.0;
    v.z = 0.0;
    _mm_store_ps(reinterpret_cast<float*>(&arrival.position), _mm_load_ps(reinterpret_cast<float*>(&v)));
    name = n;
    flag194 = 1;
    unk170 = 1;
    unk195 = 2;
    unk196 = 10;
    unk480 = 0;
    unk484 = 0;
    if (g_clientExoApp->saveGame) {
        Gff4::BlockRef b;
        g_clientExoApp->saveGame->GetCampaignStruct(&b);
        if (b.block) {
            CGameObject_data.Set(b.GetRawDword(0x17, CGameObject_data.Get()));
        }
    }
    CGameObjectArray* objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), reinterpret_cast<GameObject*>(this)));
    currentEvent = 0;
    redirectedEvent = 0;
    overrideArea = 0;
    areaList = 0;
    timer = new ObjectTimer;
    worldMap = new WorldMap;
    journal = new Journal;
    armyControl = new ArmyControl;
    field_0x498 = new TutorialControl;
}
