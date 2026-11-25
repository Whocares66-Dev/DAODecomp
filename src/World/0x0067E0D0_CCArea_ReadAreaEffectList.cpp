#include "CCAreaOfEffectObject.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "CResARE.h"  // verified class header (tools/adopt.py)

// best attempt, score 33 (0 = match), GPT-6.1 Terra (Codex): Score 33, first difference +0x4f; offsets +0x4c-0x113, +0x185, +0x1c8 and +0x1f9 differ. Correct 627-byte size and frame, calls and branches. Shared count with GFF3 element and temporary with default, returned 1, moved index initialization and reordered zero stores; declaration and initialization permutations did not fix stack allocation. Compiler puts allocation temporary at esp+0x34 instead of +0x1c, shifting both BlockRefs by four bytes; default also occupies the temporary BlockRef slot. Suspect local lifetime or source scope shapes needed to reuse the allocation slot.
namespace Gff4 {

struct FieldSize {
    unsigned int v;
    FieldSize(unsigned int x) { v = x; }
    FieldSize(const FieldSize& o) { v = o.v; }
};
class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};
class Block {
public:
    File* file;
    unsigned int ReadUint32Checked(unsigned int offset, FieldSize unused);
};

struct BlockRef {
    Block* a;
    unsigned int b;
    unsigned int offset;
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    unsigned int GetListCount();
    BlockRef* GetStructListElement(BlockRef* out, unsigned int index);
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
};
}


unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, unsigned int* defaultValue)
{
    Gff4::TemplateView view;
    a->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(fieldId));
    if (field != 0) {
        return a->ReadUint32Checked(b + field->unk08, *reinterpret_cast<const FieldSize*>(&field->typeWord));
    }
    return *defaultValue;
}

class CCArea;


class CCArea : public CGameObject, public CResARE {
public:
    int ReadAreaEffectList(void* areStruct, Gff4::BlockRef* saveStructPtr);
};

// FUNCTION: 0x0067E0D0
int CCArea::ReadAreaEffectList(void* areStruct, Gff4::BlockRef* saveStructPtr)
{
    unsigned int elem;
    Gff4::BlockRef list;
    Gff4::BlockRef entry;
    list.a = 0; list.b = 0; list.offset = 0;
    entry.a = 0; entry.b = 0; entry.offset = 0;

    if (saveStructPtr->a != 0) {
        Gff4::BlockRef tmp;
        list = *saveStructPtr->GetStructListField(&tmp, 0x3e8d);
        if (list.a != 0) {
            elem = list.GetListCount();
            unsigned int i = 0;
            if (elem > 0) {
                do {
                    entry = *list.GetStructListElement(&tmp, i);
                    if (entry.a != 0) {
                        unsigned int id;
                        { unsigned int def = -1; id = entry.GetRawDword(0x17, &def); }
                        CCAreaOfEffectObject* p = new CCAreaOfEffectObject(id);
                        if (p != 0) {
                            if (p->ReadFields(0, 0, &entry) == 0) {
                                delete p;
                            } else {
                                p->SetLocation(this, (char*)p + 0x120, 0);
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
                            p->SetLocation(this, (char*)p + 0x120, 0);
                        }
                    }
                }
        }
    }
    return 1;
}






