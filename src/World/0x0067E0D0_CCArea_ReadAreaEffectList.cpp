#include "CCArea.h"
#include "CCAreaOfEffectObject.h"
#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"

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
