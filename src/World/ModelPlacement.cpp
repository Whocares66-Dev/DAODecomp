#include "ECMemory/StringAllocator.h"
#include <string>
// Preserve the executable's out-of-line pool-string operations.
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string();
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(const std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >&);
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::~basic_string();
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >& std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::operator=(const std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >&);
#include "ECBase/ECString.h"
#include <vector>
// Select the engine allocator in this unit without changing shared declarations.
#define wstring basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >
#include "../../include/EC/ModelPlacement.h"
#undef wstring
#include "Gff4/StructReader.h"
template<> void std::vector<EC::ModelPlacement::LightmapAtlas>::push_back(const EC::ModelPlacement::LightmapAtlas&);
#define unkC4 unkB0.name.size()
#define unk10 unk0.unk10
#define unk14 unk0.unk14
#define unk18 unk0.unk18
#define unk1C unk0.unk1C
#define unk20 unk0.unk20
#define unkCC (*(ECBase::ECString*)((char*)&unkB0 + 0x1c))
#define unkE8 (*(int*)((char*)&unkB0 + 0x38))
#define unkF0 (*(int*)((char*)&unkB0 + 0x40))
#define unkF4 (*(ECBase::ECString*)((char*)&unkB0 + 0x44))
#define unk110 (*(ECBase::ECString*)((char*)&unkB0 + 0x60))
#define atlases (*(std::vector<LightmapAtlas>*)((char*)&unkB0 + 0x7c))
// From src/World/0x005CC5D0_EC_ModelPlacement_CreateObject.cpp
// FUNCTION: 0x005CC5D0
void* EC::ModelPlacement::CreateObject(void* placement) {
    ModelPlacement* self = (ModelPlacement*)placement;
    void* result = 0;
    if (self->unkC4 != 0) {
        GraphicsStructures::GraphicsStructuresManager* m = GraphicsStructures::GraphicsStructuresManager::Get();
        result = m->slot3(&self->unkB0);
    }
    return result;
}

// From src/World/0x005CD610_EC_ModelPlacement_ModelPlacement.cpp
// FUNCTION: 0x005CD610
EC::ModelPlacement::~ModelPlacement() {
}

// From src/World/0x005CE8A0_EC_ModelPlacement_ModelPlacement.cpp
// FUNCTION: 0x005CE8A0
EC::ModelPlacement::ModelPlacement() : overrides(EC::Vec4Arg()) {
    unk13c = 0;
    unk13d = 0;
}

// From src/World/0x005CEDD0_EC_ModelPlacement_operator.cpp
// FUNCTION: 0x005CEDD0
void* EC::ModelPlacement::operator=(void* other) {
    ModelPlacement* o = (ModelPlacement*)other;
    *(__m128*)this = *(__m128*)other;
    unk10 = o->unk10;
    unk14 = o->unk14;
    unk18 = o->unk18;
    unk1C = o->unk1C;
    unk20 = o->unk20;
    unk24 = o->unk24;
    unk40 = o->unk40;
    if (&overrides != &o->overrides) {
        ((stdext::hash_map<unsigned int, ECBase::PoolString>*)&overrides)->_Copy(&o->overrides);
    }
    unkB0.operator=(o->unkB0);
    unk13c = o->unk13c;
    unk13d = o->unk13d;
    return this;
}

// From src/World/0x005CEE60_EC_ModelPlacement_ModelPlacement_constEC_ModelPlacement.cpp
// FUNCTION: 0x005CEE60
EC::ModelPlacement::ModelPlacement(const ModelPlacement& src)
    : unk0(src.unk0), unk24(src.unk24), unk40(src.unk40), overrides(src.overrides), unkB0(src.unkB0) {
    unk13c = src.unk13c;
    unk13d = src.unk13d;
}

// From src/World/0x00A29690_EC_ModelPlacement_ReadLightmapAtlases.cpp
// FUNCTION: 0x00A29690
void EC::ModelPlacement::ReadLightmapAtlases(Gff4::StructReader* reader) {
    unsigned int count;
    struct { unsigned int name, path; } defaults;
    __declspec(align(16)) int tv[4];
    count = 0;
    void* f1 = reader->GetTemplateView(tv)->FindFieldById(0xbf5);
    unkE8 = reader->ReadDword(f1, &count);
    count = 0;
    void* f2 = reader->GetTemplateView(tv)->FindFieldById(0xbf7);
    ((ECBase::ECString*)&unkB0)->Assign(static_cast<const wchar_t*>(reader->ReadStringPtr(f2, &count)));
    count = 0;
    void* f3 = reader->GetTemplateView(tv)->FindFieldById(0xcf8);
    unk110.Assign(static_cast<const wchar_t*>(reader->ReadStringPtr(f3, &count)));
    unkF4.Assign(L"");
    unkF0 = 0;
    unkCC.Assign(L"");
    Gff4::ListReader list;
    reader->ReadList(&list, reader->GetTemplateView(tv)->FindFieldById(0xcfe));
    unsigned int* p = list.dataPtr;
    if (p != 0) {
        *(volatile unsigned int*)&count = *p;
    } else {
        count = 0;
    }
    unsigned int i = 0;
    if (i < count) {
        __declspec(align(16)) float dflt[4];
        dflt[0] = 0.0f;
        defaults.name = 0;
        dflt[1] = 0.0f;
        defaults.path = 0;
        dflt[2] = 0.0f;
        dflt[3] = 1.0f;
        do {
            Gff4::StructReader elem = list.GetStructElement(i);
            struct { Gff4::TemplateView a,c; } views;
            Gff4::TemplateView viewb;
            void* fieldA = elem.GetTemplateView(&views.a)->FindFieldById(0xcfb);
            ECBase::ECString nameA(static_cast<const wchar_t*>(elem.ReadStringPtr(fieldA, &defaults.name)));
            elem.ReadFloatVector4(tv, elem.GetTemplateView(&viewb)->FindFieldById(0xcfc), dflt);
            Math::VectorUA4f v0(tv);
            void* fieldB = elem.GetTemplateView(&views.c)->FindFieldById(0xca3);
            __declspec(align(4)) ECBase::ECString nameB(static_cast<const wchar_t*>(elem.ReadStringPtr(fieldB, &defaults.path)));
            __declspec(align(8)) LightmapAtlas atlas(nameA, &v0, nameB);
            atlases.push_back(atlas);
        } while (++i < count);
    }
}
