#include "PCH/WorldPCH.h"
#include "ECBase/ECString.h"
#include <vector>
#include "EC/ModelPlacement.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include <hash_map>
#include <intrin.h>
#include "IRoomLayout.h"

// From src/World/0x00A29690_EC_ModelPlacement_ReadLightmapAtlases.cpp
// FUNCTION: 0x00A29690
void EC::ModelPlacement::ReadLightmapAtlases(Gff4::StructReader *reader)
{
    unsigned int count;
    struct
    {
        unsigned int name, path;
    } defaults;
    __declspec(align(16)) int tv[4];
    count = 0;
    void *f1 = reader->GetTemplateView(tv)->FindFieldById(0xbf5);
    objectParams.objectId = reader->ReadDword(f1, &count);
    count = 0;
    void *f2 = reader->GetTemplateView(tv)->FindFieldById(0xbf7);
    ((ECBase::ECString *)&objectParams)->Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(f2, &count)));
    count = 0;
    void *f3 = reader->GetTemplateView(tv)->FindFieldById(0xcf8);
    objectParams.pool.Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(f3, &count)));
    objectParams.word.Assign(L"");
    objectParams.groupsMask = 0;
    objectParams.name2.Assign(L"");
    Gff4::ListReader list;
    reader->ReadList(&list, reader->GetTemplateView(tv)->FindFieldById(0xcfe));
    unsigned int *p = list.first;
    if (p != 0)
    {
        *(volatile unsigned int *)&count = *p;
    }
    else
    {
        count = 0;
    }
    unsigned int i = 0;
    if (i < count)
    {
        __declspec(align(16)) float dflt[4];
        dflt[0] = 0.0f;
        defaults.name = 0;
        dflt[1] = 0.0f;
        defaults.path = 0;
        dflt[2] = 0.0f;
        dflt[3] = 1.0f;
        do
        {
            Gff4::StructReader elem = list.GetStructElement(i);
            struct
            {
                Gff4::TemplateView a, c;
            } views;
            Gff4::TemplateView viewb;
            void *fieldA = elem.GetTemplateView(&views.a)->FindFieldById(0xcfb);
            ECBase::ECString nameA(static_cast<const wchar_t *>(elem.ReadStringPtr(fieldA, &defaults.name)));
            elem.ReadFloatVector4(tv, elem.GetTemplateView(&viewb)->FindFieldById(0xcfc), dflt);
            Math::VectorUA4f v0(tv);
            void *fieldB = elem.GetTemplateView(&views.c)->FindFieldById(0xca3);
            __declspec(align(4)) ECBase::ECString nameB(
                static_cast<const wchar_t *>(elem.ReadStringPtr(fieldB, &defaults.path)));
            __declspec(align(8)) LightmapAtlas atlas(nameA, &v0, nameB);
            objectParams.meshes.push_back(atlas);
        } while (++i < count);
    }
}

// From src/World/0x00A29A80_EC_ReadModelPlacement.cpp
// FUNCTION: 0x00A29A80
void IRoomLayout::ReadModelPlacement(Gff4::StructReader *reader, EC::ModelPlacement *record)
{
    EC::ModelPlacement *rec = record;
    Gff4::StructReader *rd = reader;
    struct __declspec(align(16))
    {
        float x, y, z, w;
    } defaults;
    const wchar_t *stringDefault;
    struct __declspec(align(16)) Aligned4
    {
        float x, y, z, w;
    };
    Aligned4 v80;

    defaults.x = 0.0f;
    defaults.y = 0.0f;
    defaults.z = 0.0f;

    void *fld;
    rd->ReadFloatVector3(&v80, rd->GetTemplateView().FindFieldById(4), &defaults.x);
    defaults.x = 0.0f;
    defaults.y = 0.0f;
    defaults.z = 0.0f;
    defaults.w = 1.0f;
    *(__m128 *)&rec->transform = *(__m128 *)&v80;

    const Math::VectorUA4f *q = (const Math::VectorUA4f *)rd->ReadFloatVector4ById(&Math::VectorUA4f(), 5, &defaults);
    float *d = &rec->transform.orientationX;
    d[0] = q->x;
    d[1] = q->y;
    d[2] = q->z;
    d[3] = q->w;

    rec->isProp =
        (rec->objectParams.name.size() > 4 && rec->objectParams.name.CheckedSubstring(0u, 4u).EqualsNoCase(L"prp_"))
            ? 1
            : 0;

    rec->transform.scale = 1.0f;
    fld = rd->GetTemplateView().FindFieldById(0xbf3);
    if (fld != 0)
    {
        float d8 = 0.0f;
        fld = rd->GetTemplateView().FindFieldById(0xbf3);
        rec->transform.scale = rd->ReadFloat(fld, &d8);
    }

    fld = rd->GetTemplateView().FindFieldById(0xdb0);
    if (fld != 0)
    {
        const wchar_t *def = 0;
        fld = rd->GetTemplateView().FindFieldById(0xdb0);
        rec->defaultAnimation.Assign((const wchar_t *)rd->ReadStringPtr(fld, &def));
    }

    fld = rd->GetTemplateView().FindFieldById(0xdb1);
    if (fld != 0)
    {
        const wchar_t *def = 0;
        fld = rd->GetTemplateView().FindFieldById(0xdb1);
        rec->blendTreeName.Assign((const wchar_t *)rd->ReadStringPtr(fld, &def));
    }

    fld = rd->GetTemplateView().FindFieldById(0xc25);
    if (fld != 0)
    {
        unsigned char d1 = 0;
        fld = rd->GetTemplateView().FindFieldById(0xc25);
        rec->cutAwayOverride = rd->ReadByte(fld, &d1);
    }

    fld = rd->GetTemplateView().FindFieldById(0xdb2);
    Gff4::ListReader list;
    rd->ReadList(&list, fld);
    unsigned int count;
    count = list.first ? *list.first : 0;
    _ReadWriteBarrier();

    unsigned int i = 0;
    if (i < count)
    {
        defaults.x = 0.0f;
        defaults.y = 0.0f;
        defaults.z = 0.0f;
        defaults.w = 1.0f;
        stringDefault = 0;
        do
        {
            Gff4::StructReader elem = list.GetStructElement(i);
            fld = elem.GetTemplateView().FindFieldById(0xdb3);
            const wchar_t *ps = (const wchar_t *)elem.ReadStringPtr(fld, &stringDefault);
            {
                ECBase::ECString key(ps);
                Aligned4 value;
                elem.ReadFloatVector4(&value, elem.GetTemplateView().FindFieldById(0xdb4), &defaults.x);
                Math::VectorUA4f src((const void *)&value);
                rec->overrides.parameters[key].Math::VectorUA4f::VectorUA4f((const void *)&src);
            }
            ++i;
        } while (i < count);
    }

    rec->ReadLightmapAtlases(rd);
}
