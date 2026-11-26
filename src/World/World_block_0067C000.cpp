#include <windows.h>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#include "CCArea.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "EC/ChunkManager.h"
#include "Resources.h"

inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void* src)
{
    if (src) {
        const CollisionOutputParameter& s = *static_cast<const CollisionOutputParameter*>(src);
        unk4 = s.unk4;
        f8 = s.f8; fC = s.fC; f10 = s.f10;
        f14 = s.f14; f18 = s.f18; f1C = s.f1C;
        i20 = s.i20; i24 = s.i24; i28 = s.i28; i2C = s.i2C;
        f30 = s.f30; i34 = s.i34; i38 = s.i38; i3C = s.i3C;
    } else {
        f8 = 0.0f;
        fC = 0.0f;
        i3C = 0;
        f10 = 0.0f;
        i20 = 0;
        f14 = 0.0f;
        i24 = 0;
        f18 = 0.0f;
        i28 = -1;
        i2C = 0;
        f1C = 1.0f;
        const_cast<int&>(unk4) = 0;
        i34 = -1;
        i38 = -1;
        f30 = 0.0f;
    }
}



class __declspec(align(16)) SegPoint {
public:
    float x;
    float y;
    float z;
    float w;
};

__forceinline void CopyPoint(SegPoint* d, void* s) {
    d->x = ((float*)s)[0];
    d->y = ((float*)s)[1];
    d->z = ((float*)s)[2];
}

__forceinline unsigned int GetDword(Gff4::BlockRef* b, unsigned int id, unsigned int def) { return b->GetRawDword(id, &def); }
class CCArea;
class CCSoundObject : public CGameObject {
public:
 char pad[0x4b0-0x18];
 CCSoundObject(int objectId);
 virtual ~CCSoundObject();
 int LoadFromSaveStruct(Gff4::BlockRef* saveStruct);
 int LoadFromAreaStruct(void* gff, void* gffStruct);
 void AddToArea(void* area);
};
__forceinline CCSoundObject* NewSound(int id) { return new CCSoundObject(id); }

inline Resources::~Resources() { Release(); }

// From src/World/0x0067CFA0_CCArea_IsSegmentClearExceptMover.cpp
// FUNCTION: 0x0067CFA0
bool CCArea::IsSegmentClearExceptMover(void* from, void* to, void* controller, bool excludeCreatures)
{
    static const double s_segmentHeightOffset = 0.5000009999999975;
    if (scene != 0) {
        Physics::PhysicsScene* ps = (Physics::PhysicsScene*)scene->GetPhysicsScene(0);
        if (ps != 0) {
            SegPoint pts[2];
            SegPoint& a = pts[0];
            SegPoint& b = pts[1];
            a.x = ((float*)from)[0];
            a.y = ((float*)from)[1];
            a.z = ((float*)from)[2];
            b.x = ((float*)to)[0];
            b.y = ((float*)to)[1];
            b.z = ((float*)to)[2];
            a.z = (float)(a.z + s_segmentHeightOffset);
            b.z = (float)(b.z + s_segmentHeightOffset);
            unsigned int mask = 0x2011124;
            if (!excludeCreatures) {
                mask = 0x2011134;
            }
            Math::CollisionOutputParameter out(0);
            if (!reinterpret_cast<bool (__thiscall*)(Physics::PhysicsScene*, void*, void*, void*, int, int)>((*reinterpret_cast<void***>(ps))[4])(ps, &out, &b, &a, mask, 0)) {
                return true;
            }
            if ((out.i20 & 0x10) != 0 && out.i28 == **(int**)((char*)controller + 0x10)) {
                return true;
            }
        }
    }
    return false;
}

// From src/World/0x0067DA40_CCArea_ReadSoundList.cpp
// FUNCTION: 0x0067DA40
int CCArea::ReadSoundList(unsigned int* areStruct, Gff4::BlockRef* saveStructPtr)
{
    unsigned int slot;
    CCArea* area = this;
    Gff4::BlockRef tmp;
    char listBuf[20];
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    list.block = 0; list.unk4 = 0; list.offset = 0;
    elem.block = 0; elem.unk4 = 0; elem.offset = 0;
    if (saveStructPtr->block == 0) goto fallback;
    {
        Gff4::BlockRef* r = saveStructPtr->GetStructListField(&tmp, 0x3e93);
        list.block = r->block; list.unk4 = r->unk4; list.offset = r->offset;
        if (list.block != 0) {
            unsigned int count = list.GetListCount();
            for (unsigned int index = 0; index < count; ++index) {
                    Gff4::BlockRef* e = (Gff4::BlockRef*)list.GetStructListElement(&tmp, index);
                    elem.block = e->block; elem.unk4 = e->unk4; elem.offset = e->offset;
                    if (elem.block != 0) {
                        int id = GetDword(&elem, 0x17, 0xffffffff);
                        CCSoundObject* obj = NewSound(id);
                        if (obj != 0) {
                            if (obj->LoadFromSaveStruct(&elem)) obj->AddToArea(area);
                            else delete obj;
                        }
                    }
            }
            goto done;
        }
    }
fallback:
    {
        CResGFF* g = (CResGFF*)((char*)this + 0x18);
        if (g->GetList(listBuf, areStruct, "SoundList")) {
            slot = g->GetListCount(listBuf);
            unsigned int index = 0;
            if (index < slot) {
                do {
                    unsigned int handle;
                    if (g->GetListElement(&handle, (unsigned int*)listBuf, index) && g->GetStructType(&handle) == 6) {
                        int success;
                        unsigned int oid = g->ReadFieldDWORD(&handle, "ObjectId", &success, 0xffffffff);
                        CCSoundObject* obj = new CCSoundObject(oid);
                        if (obj != 0) {
                            if (obj->LoadFromAreaStruct(static_cast<CResGFF*>(area), &handle)) obj->AddToArea(area);
                            else delete obj;
                        }
                    }
                    index++;
                } while (index < slot);
            }
        }
    }
done:
    return 1;
}

// From src/World/0x0067F290_CCArea_LoadLayout.cpp
// FUNCTION: 0x0067F290
bool CCArea::LoadLayout(void* are_gff) {
    int success = 0;
    layoutName = ReadFieldCExoString(are_gff, "Layout", &success, L"");
    if (g_clientExoApp->GetModule() != 0 && !g_clientExoApp->GetModule()->unk174) {
        ECBase::ECString rim = layoutName + L".rim";
        ECResMan::Manager()->LoadRim(&rim, false, 0, 0, -1, -1, -1);
    }
    EC::ChunkManager* layout = chunkManager_658;
    if (layout != 0) {
        unsigned int id = CGameObject_data.Get();
        bool loaded = layout->Load(&layoutName, id);
        Resources res(layout->res420);
        if (loaded) {
            LoadPathfindExport(&res);
            LoadLevelPhysics(&res);
        }
        return loaded;
    }
    return false;
}
