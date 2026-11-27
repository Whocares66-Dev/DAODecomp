#include "CDataArrays.h"
#include "Gff4/BlockRef.h"
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CResGFF.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"

template<> unsigned int std::vector<int>::size() const;

template<> unsigned int std::vector<float>::size() const;

template<> unsigned int std::vector<unsigned int>::size() const;

template<> unsigned int std::vector<ECBase::ECString>::size() const;

struct Vector4Array {
    int pad;
    unsigned int count;
    Math::Vector4f* At(unsigned int);
};

#define unk0 unk0; void _Tidy() throw()

#undef unk0

namespace {
struct FieldArgument {
    unsigned int value;
    FieldArgument(unsigned int v) : value(v) {}
    FieldArgument(const FieldArgument& other) : value(other.value) {}
};
struct LocalTemplate : Gff4::Template {
    LocalTemplate(unsigned int id) : Gff4::Template(id) {}
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) {
        typedef void (Gff4::Template::*Add)(unsigned int, Gff4::FieldType);
        typedef void (Gff4::Template::*LegacyAdd)(unsigned int, FieldArgument);
        (this->*reinterpret_cast<LegacyAdd>(static_cast<Add>(&Gff4::Template::AddField)))(id, FieldArgument(v));
    }
};
}

// FUNCTION: 0x00A5AA60
void CDataArrays::WriteToSave(void* resArg, unsigned int parent, void* blockArg) {
    CResGFF* res = (CResGFF*)resArg;
    Gff4::BlockRef* block = (Gff4::BlockRef*)blockArg;
    // Keep serialization working storage together to preserve its stack layout.
    struct {
        int field;
        unsigned char unk4, unk5, unk6, byteValue;
        int unk8;
        Gff4::BlockRef floats, quaternions, integers, vectors, objects, strings, flags;
    }
    temporary;
    char list[20];
    int element;
    if (block->block) {
        block->GetStructFieldRef(&temporary.integers, 0x4101);
        ECBase::ECDynArray<int>* pa = (ECBase::ECDynArray<int>*)integers;
        if (temporary.integers.block) {
            unsigned n = pa && pa->RawFirst() ? (unsigned)(pa->RawLast() - pa->RawFirst()) : 0;
            temporary.integers.ResizeList(n);
            for (unsigned i = 0; i < n; ++i) {
                int* v = &(*pa)[i];
                temporary.integers.SetListElementDword(i, v);
            }
        }
        block->GetStructFieldRef(&temporary.floats, 0x4102);
        ECBase::ECDynArray<float>* pb = (ECBase::ECDynArray<float>*)floats;
        if (temporary.floats.block) {
            unsigned n = pb && pb->RawFirst() ? (unsigned)(pb->RawLast() - pb->RawFirst()) : 0;
            temporary.floats.ResizeList(n);
            for (unsigned i = 0; i < n; ++i) {
                float* v = &(*pb)[i];
                temporary.floats.SetListElementFloat(i, v);
            }
        }
        block->GetStructFieldRef(&temporary.flags, 0x4103);
        ECBase::ECDynArray<int>* pc = (ECBase::ECDynArray<int>*)flags;
        if (temporary.flags.block) {
            unsigned n = pc && pc->RawFirst() ? (unsigned)(pc->RawLast() - pc->RawFirst()) : 0;
            temporary.flags.ResizeList(n);
            for (unsigned i = 0; i < n; ++i) {
                int* v = &(*pc)[i];
                temporary.byteValue = (unsigned char)*v;
                temporary.flags.SetListUInt8(i, &temporary.byteValue);
            }
        }
        block->GetStructFieldRef(&temporary.objects, 0x4104);
        ECBase::ECDynArray<unsigned>* pd = (ECBase::ECDynArray<unsigned>*)objects;
        if (temporary.objects.block) {
            unsigned n = pd && pd->RawFirst() ? (unsigned)(pd->RawLast() - pd->RawFirst()) : 0;
            temporary.objects.ResizeList(n);
            for (unsigned i = 0; i < n; ++i) {
                unsigned* v = &(*pd)[i];
                temporary.objects.SetListElementDword(i, (int*)v);
            }
        }
        block->GetStructFieldRef(&temporary.quaternions, 0x4107);
        Vector4Array* pe = (Vector4Array*)quaternions;
        if (temporary.quaternions.block) {
            unsigned n = pe ? pe->count : 0;
            temporary.quaternions.ResizeList(n);
            for (unsigned i = 0; i < n; ++i) temporary.quaternions.SetListElementVector4(i, pe->At(i));
        }
        block->GetStructFieldRef(&temporary.vectors, 0x4106);
        Vector4Array* pf = (Vector4Array*)vectors;
        if (temporary.vectors.block) {
            unsigned n = pf ? pf->count : 0;
            temporary.vectors.ResizeList(n);
            for (unsigned i = 0; i < n; ++i) temporary.vectors.SetListElementVector3(i, (float*)pf->At(i));
        }
        block->GetStructFieldRef(&temporary.strings, 0x4105);
        unsigned n;
        ECBase::ECDynArray<ECBase::ECString>* pg = (ECBase::ECDynArray<ECBase::ECString>*)strings;
        if (temporary.strings.block) {
            if (pg) n = pg->Count();
            else n = 0;
            temporary.strings.ResizeList(n);
            for (unsigned i = 0; i < n; ++i) {
                ECBase::ECString* v = &(*pg)[i];
                temporary.strings.SetListElementString(i, v);
            }
        }
    }
    else if (res) {
        res->AddStructField(&temporary.field, (void*)parent, "DataArray", 0);
        {
            ECBase::ECDynArray<int>* p = (ECBase::ECDynArray<int>*)flags;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0) {
                res->AddList(list, &temporary.field, "BoolList");
                for (unsigned i = 0; i < p->size(); ++i) {
                    res->AddListElement(&element, list, 0x3434);
                    int* v = &(*p)[i];
                    res->WriteFieldBYTE(&element, (unsigned char)*v, "Value");
                }
            }
        }
        {
            ECBase::ECDynArray<float>* p = (ECBase::ECDynArray<float>*)floats;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0) {
                res->AddList(list, &temporary.field, "FloatList");
                for (unsigned i = 0; i < p->size(); ++i) {
                    res->AddListElement(&element, list, 0x3434);
                    float* v = &(*p)[i];
                    res->WriteFieldFLOAT(&element, *v, "Value");
                }
            }
        }
        {
            ECBase::ECDynArray<int>* p = (ECBase::ECDynArray<int>*)integers;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0) {
                res->AddList(list, &temporary.field, "IntList");
                for (unsigned i = 0; i < p->size(); ++i) {
                    res->AddListElement(&element, list, 0x3434);
                    int* v = &(*p)[i];
                    res->WriteFieldINT(&element, *v, "Value");
                }
            }
        }
        {
            ECBase::ECDynArray<unsigned>* p = (ECBase::ECDynArray<unsigned>*)objects;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0) {
                res->AddList(list, &temporary.field, "ObjectList");
                for (unsigned i = 0; i < p->size(); ++i) {
                    res->AddListElement(&element, list, 0x3434);
                    unsigned* v = &(*p)[i];
                    res->WriteFieldDWORD(&element, *v, "Value");
                }
            }
        }
        {
            Vector4Array* p = (Vector4Array*)quaternions;
            if (p->count > 0) {
                res->AddList(list, &temporary.field, "QuatList");
                for (unsigned i = 0; i < p->count; ++i) {
                    res->AddListElement(&element, list, 0x3434);
                    res->WriteFieldFLOAT(&element, p->At(i)->x, "x");
                    res->WriteFieldFLOAT(&element, p->At(i)->y, "y");
                    res->WriteFieldFLOAT(&element, p->At(i)->z, "z");
                    res->WriteFieldFLOAT(&element, p->At(i)->w, "w");
                }
            }
        }
        {
            ECBase::ECDynArray<ECBase::ECString>* p = (ECBase::ECDynArray<ECBase::ECString>*)strings;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0) {
                res->AddList(list, &temporary.field, "StringList");
                for (unsigned i = 0; i < p->size(); ++i) {
                    res->AddListElement(&element, list, 0x3434);
                    ECBase::ECString* v = &(*p)[i];
                    res->WriteFieldCExoString(&element, *v, "Value");
                }
            }
        }
        {
            Vector4Array* p = (Vector4Array*)vectors;
            if (p->count > 0) {
                res->AddList(list, &temporary.field, "VectorList");
                for (unsigned i = 0; i < p->count; ++i) {
                    res->AddListElement(&element, list, 0x3434);
                    res->WriteFieldFLOAT(&element, p->At(i)->x, "x");
                    res->WriteFieldFLOAT(&element, p->At(i)->y, "y");
                    res->WriteFieldFLOAT(&element, p->At(i)->z, "z");
                }
            }
        }
    }
}

// FUNCTION: 0x00A5C6D0
unsigned int CDataArrays::DefineSaveStruct(void* templateSet)
{
    LocalTemplate local(0x31415444);
    local.AddFieldInline(0x4101, 0x80000005);
    local.AddFieldInline(0x4102, 0x80000008);
    local.AddFieldInline(0x4103, 0x80000000);
    local.AddFieldInline(0x4104, 0x80000004);
    local.AddFieldInline(0x4105, 0x8000000e);
    local.AddFieldInline(0x4106, 0x8000000a);
    local.AddFieldInline(0x4107, 0x8000000d);
    return ((Gff4::RootedFile*)templateSet)->AddTemplate(&local);
}
