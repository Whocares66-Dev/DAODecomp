#include "EC/ChunkManager.h"
#include "CCArea.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#include "CCAreaOfEffectObject.h"
#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "KDCreatureNode.h"
#include "KDCreatureBranch.h"

template<> void std::vector<IKDNode*>::push_back(IKDNode* const& value);

class RoomLayout {
public:
    char pad0[0x14];
    int roomId;
};

void __cdecl _invalid_parameter_noinfo();
class CCSoundObject { public: int pad0[0xb8/4]; ECBase::ECString tag; void SetActive(bool); };
class CClientExoApp { public: CCSoundObject* GetSoundObjectById(unsigned); };
extern CClientExoApp* g_clientExoApp;

inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void* src)
{
    if (src) {
        *this = src;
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

// SAMEUNIT: GetRawDword 0x0047C8E0's body (its own file: src/Resources/0x0047C8E0_Gff4_BlockRef_GetRawDword.cpp) must be
// visible here: the caller's stack packing (the default value and the new expression's temporary share a slot)
// depends on it.
unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, unsigned int* defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return block->ReadUint32Checked(unk4 + field->unk08, reinterpret_cast<const TypeWord&>(field->typeWord));
    }
    return *defaultValue;
}

// From src/World/0x0067B200_CCArea_UpdateLayout.cpp
// FUNCTION: 0x0067B200
void CCArea::UpdateLayout()
{
    chunkManager_658->Update();
}

// From src/World/0x0067B430_CCArea_GetRoomById.cpp
// FUNCTION: 0x0067B430
void* CCArea::GetRoomById(int id)
{
    EC::ChunkManager* cm = chunkManager_658;
    if (cm != 0) {
        void* p = cm->GetLayoutChunk();
        if (p != 0 && ((RoomLayout*)cm->GetLayoutChunk())->roomId == id)
            return cm->GetLayoutChunk();
        int index = 0;
        int count = cm->GetRoomCount();
        if (count > 0) {
            do {
                void* r = cm->GetRoomAtIndex(index);
                if (r != 0 && ((RoomLayout*)r)->roomId == id)
                    return r;
                index = index + 1;
                count = cm->GetRoomCount();
            } while (index < count);
        }
    }
    return 0;
}

// From src/World/0x0067B4B0_CCArea_GetRoomCount.cpp
// FUNCTION: 0x0067B4B0
unsigned int CCArea::GetRoomCount()
{
    EC::ChunkManager* cm = chunkManager_658;
    if (cm != 0)
        return cm->GetRoomCount();
    return 0;
}

// From src/World/0x0067B4D0_CCArea_IsChunkedLayout.cpp
// FUNCTION: 0x0067B4D0
bool CCArea::IsChunkedLayout()
{
    if (chunkManager_658 != 0) {
        return chunkManager_658->layoutType == 1 ? true : false;
    }
    return false;
}

// From src/World/0x0067C230_CCArea_ActivateSoundByTag.cpp
// FUNCTION: 0x0067C230
unsigned char CCArea::ActivateSoundByTag(const ECBase::ECString& tag, bool active) {
 bool found=false;
 unsigned count=objectIds.size();
 for(unsigned i=0; i<count; ++i) {
  CCSoundObject* obj=g_clientExoApp->GetSoundObjectById(objectIds[i]);
  if(obj && obj->tag==tag) { obj->SetActive(active); found=true; }
 }
 return found;
}

// From src/World/0x0067C530_CCArea_IsSegmentClear.cpp
// FUNCTION: 0x0067C530
bool CCArea::IsSegmentClear(void* from, void* to)
{
    if (scene != 0) {
        Physics::PhysicsScene* ps = (Physics::PhysicsScene*)scene->GetPhysicsScene(0);
        if (ps != 0) {
            Math::CollisionOutputParameter out(0);
            // PhysicsScene::vf10 has an incomplete signature in the shared header.
            typedef bool (__thiscall *SegmentQuery)(Physics::PhysicsScene*, void*, void*, void*, int, int);
            if (!(*reinterpret_cast<SegmentQuery**>(ps))[4](ps, &out, from, to, 0x24, 0)) {
                return true;
            }
        }
    }
    return false;
}

// From src/World/0x0067E0D0_CCArea_ReadAreaEffectList.cpp
// FUNCTION: 0x0067E0D0
int CCArea::ReadAreaEffectList(void* areStruct, Gff4::BlockRef* saveStructPtr)
{
    unsigned int elem;
    Gff4::BlockRef list;
    Gff4::BlockRef entry;
    list.block = 0; list.unk4 = 0; list.offset = 0;
    entry.block = 0; entry.unk4 = 0; entry.offset = 0;

    if (saveStructPtr->block != 0) {
        Gff4::BlockRef tmp;
        list = *saveStructPtr->GetStructListField(&tmp, 0x3e8d);
        if (list.block != 0) {
            elem = list.GetListCount();
            unsigned int i = 0;
            if (elem > 0) {
                do {
                    entry = *(Gff4::BlockRef*)list.GetStructListElement(&tmp, i);
                    if (entry.block != 0) {
                        unsigned int id;
                        { unsigned int def = -1; id = entry.GetRawDword(0x17, &def); }
                        CCAreaOfEffectObject* p = new CCAreaOfEffectObject(id);
                        if (p != 0) {
                            if (p->ReadFields(0, 0, &entry) == 0) {
                                delete p;
                            } else {
                                p->SetLocation(this, &p->position, 0);
                            }
                        }
                    }
                    i = i + 1;
                } while (i < elem);
            }
            return 1;
        }
    }

    char listBuf[20];
    unsigned int idx;
    if (CResGFF::GetList(listBuf, (unsigned int*)areStruct, "AreaEffectList") != 0) {
        for (idx = 0; idx < CResGFF::GetListCount(listBuf); idx = idx + 1) {
                if (CResGFF::GetListElement(&elem, reinterpret_cast<unsigned int*>(listBuf), idx) != 0 &&
                    CResGFF::GetStructType((unsigned int*)&elem) == 0xd) {
                    CCAreaOfEffectObject* p = new CCAreaOfEffectObject(0xffffffff);
                    if (p != 0) {
                        if (p->ReadFields(static_cast<CResGFF*>(this), &elem, &entry) == 0) {
                            delete p;
                        } else {
                            p->SetLocation(this, &p->position, 0);
                        }
                    }
                }
        }
    }
    return 1;
}

// From src/World/0x0067F5F0_CCArea_DestroyOwnedObjects.cpp
// FUNCTION: 0x0067F5F0
void CCArea::DestroyOwnedObjects()
{
    while (ownedObjects.size() != 0) {
        CGameObject* obj = (CGameObject*)*ownedObjects.GetOrDefault(0);
        ownedObjects.RemoveAt(0);
        delete obj;
    }
}

// From src/World/0x00685A60_CCArea_AllocCreatureTreeNode.cpp
// FUNCTION: 0x0067B810
KDCreatureNode::KDCreatureNode()
{
    flags = 0;
    creature = 0;
    nextByX = 0;
    nextByY = 0;
}

// FUNCTION: 0x0067E3B0
KDCreatureBranch::KDCreatureBranch()
{
    split = 0.0f;
    left = 0;
    right = 0;
    axis = 0;
    roomMask[4] = 0;
    roomMask[5] = 0;
    roomMask[6] = 0;
    roomMask[7] = 0;
    roomMask[0] = 0;
    roomMask[1] = 0;
    roomMask[2] = 0;
    roomMask[3] = 0;
}

// FUNCTION: 0x00685A60
IKDNode* CCArea::AllocCreatureTreeNode(int type)
{
    ECBase::ECDynArray<IKDNode*>& pool = nodePools[type];
    IKDNode* node;
    if (treeNodesUsed[type] < pool.size()) {
        node = *pool.GetOrDefault(treeNodesUsed[type]);
    } else {
        KDCreatureNode* leaf = 0;
        KDCreatureBranch* branchNode = 0;
        switch (type) {
        case 0:
            leaf = new KDCreatureNode();
            break;
        case 1:
            branchNode = new KDCreatureBranch();
            break;
        default:
            return 0;
        }
        node = type == 0 ? static_cast<IKDNode*>(leaf) : branchNode;
        IKDNode* entry = node;  // pushed by address: node itself stays in a register
        pool.push_back(entry);
    }
    ++treeNodesUsed[type];
    return node;
}

// From src/World/0x00687980_CCArea_AddObjectToTeam.cpp
// FUNCTION: 0x00687980
void CCArea::AddObjectToTeam(CGameObject* object, int team)
{
    if (team != -1) {
        int type = object->objectType;
        TeamMap* map = GetTeamMapForType(type);
        ECBase::ECDynArray<void*>* list = map->FindValue(team);
        if (list == 0) {
            list = new ECBase::ECDynArray<void*>(0);
            map->entries.insert(std::pair<const int, ECBase::ECDynArray<void*>*>(team, list));
        }
        void* id = (void*)object->CGameObject_data.Get();
        list->push_back(id);
    }
}
