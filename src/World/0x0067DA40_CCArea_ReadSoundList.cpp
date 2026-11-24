#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
namespace Gff4 {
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
class CResGFF {
public:
 virtual ~CResGFF();
 int GetList(void* outList, unsigned int* structHandle, char* label);
 unsigned int GetListCount(void* list);
 int GetListElement(unsigned int* outStruct, unsigned int* list, unsigned int index);
 unsigned int GetStructType(unsigned int* structHandle);
 unsigned int ReadFieldDWORD(void* structRef, char* label, int* success, unsigned int defaultValue);
};
class CResARE : public CResGFF {};
class CCArea : public CGameObject, public CResARE {
public:
 int ReadSoundList(unsigned int* areStruct, Gff4::BlockRef* saveStructPtr);
};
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
