#include <xmmintrin.h>
namespace std
{
struct wstring
{
    int unk0;
    char buf[16];
    unsigned size, capacity;
    wstring();
    wstring(const wstring&) throw();
    ~wstring();
};
} // namespace std
namespace Gff4
{
struct StructReader
{
    int pad[3];
    void* dataPtr;
    std::wstring ReadWStringById(unsigned, const std::wstring&);
};
} // namespace Gff4
namespace SmartData
{
struct Attribute
{
    int Get();
};
} // namespace SmartData
namespace ECBase
{
struct ECString;
}
struct Vector3
{
    float x, y, z;
    static int __cdecl Equals(const Vector3*, const Vector3*);
};
struct Vector4
{
    float x, y, z, w;
};
class CResRef
{
  public:
    CResRef SetFromWString(const std::wstring&);
    int EqualsWString(const std::wstring*);
    char pad[0x41];
};
class CCArea
{
  public:
    int pad;
    SmartData::Attribute attribute;
};
class CSAreaList
{
  public:
    CCArea* FindArea(ECBase::ECString*);
};
class CCModule
{
  public:
    char pad[0x2cc];
    CSAreaList* areaList;
    Gff4::StructReader GetAreaRowByTag(std::wstring);
    int GetWaypointIdByTag(const std::wstring*);
};
class CCObject
{
  public:
    char pad[0x254];
    int unk254;
};
class CCreature
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual CCObject* vf10();
};
class CCPlayer
{
  public:
    CCreature* GetControlledCreature();
};
class ModuleResourceManager
{
  public:
    bool GetAreaListName(std::wstring*);
};
class CWayPoint
{
  public:
    char pad[0x120];
    __m128 position, facing;
};
class CClientExoApp
{
  public:
    char pad[0xc0];
    ModuleResourceManager* moduleResourceManager;
    char padc4[0xc];
    CCPlayer* player;
    CCModule* GetModule();
    CWayPoint* GetWayPointById(int);
};
extern CClientExoApp* g_clientExoApp;
struct ArrivalPoint : CResRef
{
    std::wstring areaTag;
    std::wstring waypointTag;
    int flags7C;
    __m128 position, facing;
};
class GameModeLoading
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual bool SetLoadKind(unsigned short);
    bool ReadArrivalPoint(ArrivalPoint*);
};
// FUNCTION: 0x006C7080
bool GameModeLoading::ReadArrivalPoint(ArrivalPoint* ap)
{
    bool result = false;
    Gff4::StructReader row = g_clientExoApp->GetModule()->GetAreaRowByTag(ap->areaTag);
    if (!row.dataPtr)
        return false;
    ap->SetFromWString(row.ReadWStringById(0xcdd, std::wstring()));
    ModuleResourceManager* mgr = g_clientExoApp->moduleResourceManager;
    if (mgr)
    {
        std::wstring area;
        mgr->GetAreaListName(&area);
        if (ap->EqualsWString(&area) && g_clientExoApp->GetModule()->areaList)
        {
            CCPlayer* player = g_clientExoApp->player;
            if (player && player->GetControlledCreature())
            {
                CCObject* object = player->GetControlledCreature()->vf10();
                CSAreaList* list = g_clientExoApp->GetModule()->areaList;
                CCArea* found = list->FindArea((ECBase::ECString*)&ap->areaTag);
                if (found)
                {
                    int current = object->unk254;
                    if (current == found->attribute.Get())
                        return false;
                    CWayPoint* wp = g_clientExoApp->GetWayPointById(
                        g_clientExoApp->GetModule()->GetWaypointIdByTag(&ap->waypointTag));
                    if (ap->waypointTag.size && wp)
                    {
                        ap->position = wp->position;
                        ap->facing = wp->facing;
                    }
                    else
                    {
                        __declspec(align(16)) Vector3 down = {0, 0, -1};
                        char isDown = (char)Vector3::Equals((Vector3*)&ap->facing, &down);
                        __declspec(align(16)) Vector4 v;
                        v.x = 0;
                        v.y = 0;
                        v.z = 0;
                        ap->position = *(__m128*)&v;
                        if (isDown)
                        {
                            v.x = 0;
                            v.y = 0;
                            v.z = -1;
                            ap->facing = *(__m128*)&v;
                        }
                        else
                        {
                            v.x = 0;
                            v.y = 1;
                            v.z = 0;
                            ap->facing = *(__m128*)&v;
                        }
                    }
                    SetLoadKind(5);
                    result = true;
                }
            }
        }
        else
        {
            SetLoadKind(4);
            result = true;
        }
    }
    return result;
}
