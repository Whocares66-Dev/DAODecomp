#include "CCArea.h"
#include "CCWayPoint.h"
#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"

// SAMEUNIT: GetRawDword 0x0047C8E0's body must be visible here for ReadWaypointList's stack packing.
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

// FUNCTION: 0x0067DE40
int CCArea::ReadWaypointList(void* areStruct, Gff4::BlockRef* saveStructPtr)
{
    unsigned int elem;
    Gff4::BlockRef entry;
    Gff4::BlockRef list;
    int success;
    list.block = 0; list.unk4 = 0; list.offset = 0;
    entry.block = 0; entry.unk4 = 0; entry.offset = 0;

    if (saveStructPtr->block != 0) {
        Gff4::BlockRef tmp;
        list = *saveStructPtr->GetStructListField(&tmp, 0x3e8f);
        if (list.block != 0) {
            unsigned int count = list.GetListCount();
            unsigned int i = 0;
            if (count > 0) {
                do {
                    entry = *(Gff4::BlockRef*)list.GetStructListElement(&tmp, i);
                    if (entry.block != 0) {
                        unsigned int id;
                        { unsigned int def = -1; id = entry.GetRawDword(0x17, &def); }
                        CCWayPoint* p = new CCWayPoint(id);
                        if (p != 0) {
                            if (p->Load(0, 0, &entry) == 0) {
                                delete p;
                            } else {
                                p->SetLocation(this, &p->position, 0);
                            }
                        }
                    }
                    i = i + 1;
                } while (i < count);
            }
            return 1;
        }
    }

    char listBuf[20];
    unsigned int idx;
    if (CResGFF::GetList(listBuf, (unsigned int*)areStruct, "WaypointList") != 0) {
        for (idx = 0; idx < CResGFF::GetListCount(listBuf); idx = idx + 1) {
            if (CResGFF::GetListElement(&elem, listBuf, idx) != 0 &&
                CResGFF::GetStructType(&elem) == 5) {
                unsigned int id = CResGFF::ReadFieldDWORD(&elem, "ObjectId", &success, 0xffffffff);
                CCWayPoint* p = new CCWayPoint(id);
                if (p != 0) {
                    if (p->Load(static_cast<CResGFF*>(this), &elem, &entry) == 0) {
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
