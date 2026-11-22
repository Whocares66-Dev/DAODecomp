#include "CGameObject.h"
#include <intrin.h>
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <xmmintrin.h>
#include <new>
#include "ResRef.h"
#define ECString ResourceECString
#include "Resources.h"
#undef ECString
#define wstring NativeWString
#define vector NativeVector
#define pair NativePair
#include "ECBase/ECString.h"
#undef pair
#undef vector
#undef wstring
#define wstring ArrivalWString
#define ResRef ArrivalResRef
#define CResRef ArrivalBaseResRef
#include "ArrivalPoint.h"
#undef CResRef
#undef ResRef
#undef wstring
#include "ObjectTimer.h"
#define wstring ReaderWString
#include "Gff4/StructReader.h"
#undef wstring
namespace std {
template<class A,class B> struct pair { A a; B b; };
template<class T> class vector { int p[4]; public: vector(unsigned); ~vector(); };
struct Node { Node *left,*parent,*right; int x; char color, nil; };
template<class T> class set; template<class T> class _Tree { protected: int p; Node* head; int size;  }; template<class T> class set : public _Tree<set<T> > { public: Node* _Buynode(); set() { head=_Buynode(); head->nil=1; head->parent=head; head->left=head; head->right=head; size=0; } ~set(); };
}
class CResRef { char data[65]; public: CResRef() {} CResRef(const char* s) { FromCString(s); } void* FromCString(const char*); CResRef SetFromWideCString(const wchar_t*); };
class CResGFF { public: virtual ~CResGFF(); int pad[45]; };
class CResIFO: public CResGFF { public: CResIFO(void*); ~CResIFO(); };
extern unsigned char DAT_00B593FA;
__declspec(align(16)) struct align16 { float x,y,z,w; };
class LocString { int p[10]; public: LocString(); ~LocString(); };

template<class T> class WStringMap { int p[11]; public: WStringMap(T); ~WStringMap(); };
namespace Gff4 { class BlockRef { public: void* a; int offset; int unk; __declspec(noalias) unsigned GetRawDword(int, const unsigned&); }; }
class ScriptVariableTable { int p[53]; public: ScriptVariableTable(); ~ScriptVariableTable(); };
class ModuleTimer : public ObjectTimer { public: ModuleTimer(); };
class WorldMap { int p[65]; public: WorldMap(); };
class Journal { int p[123]; public: Journal(); };
class ArmyControl { int p[46]; public: ArmyControl(); };
class TutorialControl { int p[41]; public: TutorialControl(); };
class SaveGame { public: void GetCampaignStruct(void*); };
class CGameObjectArray { public: unsigned AddObject(unsigned,CGameObject*); };
struct ClientLayout { char pad[0xcc]; CGameObjectArray* objects; char pad2[0x7c]; SaveGame* saveGame; };
extern CClientExoApp* g_clientExoApp;
class CCArea; class CScriptEvent; class CSAreaList;
class CCModule : public CGameObject, public CResIFO {
public:
 struct TagIndexEntry {}; struct AreaListEntry {}; struct Unknown1 {}; struct Unknown2 {};
 ArrivalPoint arrival;
 int unk170; bool unk174; char pad175[3]; std::set<void*> disabledEvents;
 std::vector<Unknown1> unk184; bool flag194; char unk195,unk196,pad197;
 std::vector<TagIndexEntry> tagIndex; LocString loc1,loc2;
 std::wstring eventScriptName, unk214, name, unk24c;
 std::vector<std::wstring> extraEventScriptNames, unk278;
 ResRef unk288; CSAreaList* areaList; WStringMap<void*> areaMap;
 std::vector<AreaListEntry> addInAreaMaps;
 struct Unk30c { int a, b, c, d; Unk30c() : a(0), b(0), d(0) {} };
 Unk30c unk30c;
 int unk31c,unk320,unk324,unk328;
 std::vector<Gff4::StructReader> unk32c; int unk33c;
 std::vector<std::pair<std::wstring,std::wstring> > linkedMiniMaps;
 std::wstring unk350,unk36c;
 CCArea* overrideArea; CScriptEvent* redirectedEvent; CScriptEvent* currentEvent;
 ScriptVariableTable variableTable; void* unk468; Resources res; std::vector<Unknown2> unk470;
 int unk480,unk484; ObjectTimer* timer; WorldMap* worldMap; Journal* journal; ArmyControl* armyControl; TutorialControl* unk498;
 virtual int vf1C(); virtual void GetDebugString(void*); virtual ~CCModule(); CCModule(std::wstring);
};
// FUNCTION: 0x00604410
CCModule::CCModule(std::wstring n) : CGameObject(DAT_00B593FA, -1), CResIFO(&CResRef("CAMPAIGN")), unk174(false), unk184(0), tagIndex(0), extraEventScriptNames(0), unk278(0), areaMap((void*)-1), addInAreaMaps(0), unk31c(0),unk320(0),unk324(0),unk328(0),unk32c(0),unk33c(-1),linkedMiniMaps(0),unk470(0),worldMap(0),journal(0),armyControl(0),unk498(0)
{
 unk468=operator new(0x28);
 ((ECBase::ECString*)&arrival.areaTag)->Assign(L""); ((CResRef*)&arrival.areaResRef)->SetFromWideCString(L""); ((ECBase::ECString*)&arrival.waypointTag)->Assign(L"");
 align16 v; v.x=0.0; v.y=0.0; v.z=0.0; _mm_store_ps((float*)&arrival.facing, _mm_load_ps((float*)&v)); v.x=0.0; v.y=0.0; v.z=0.0; _mm_store_ps((float*)&arrival.position, _mm_load_ps((float*)&v));
 name=n; flag194=1; unk170=1; unk195=2; unk196=10; unk480=0; unk484=0;
 if (((ClientLayout*)g_clientExoApp)->saveGame) { Gff4::BlockRef b; ((ClientLayout*)g_clientExoApp)->saveGame->GetCampaignStruct(&b); if (b.a) { CGameObject_data.vf54(b.GetRawDword(0x17,CGameObject_data.Get())); } }
 CGameObjectArray* objects=((ClientLayout*)g_clientExoApp)->objects; CGameObject_data.vf54(objects->AddObject(CGameObject_data.Get(),this));
 currentEvent=0; redirectedEvent=0; overrideArea=0; areaList=0;
 timer=new ModuleTimer; worldMap=new WorldMap; journal=new Journal; armyControl=new ArmyControl; unk498=new TutorialControl;
}



