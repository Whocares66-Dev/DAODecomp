// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
// Isolate obsolete support declarations embedded in the verified headers.
#define _interlockedbittestandset windows_interlockedbittestandset
#define _interlockedbittestandreset windows_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define wchar_t unsigned short
#include "Resources.h"
#undef wchar_t
#define wstring NativeWideString
#include <map>
#undef wstring
#include "Gff4/TemplateView.h"
#include "Gff4/ImageView.h"
#define wstring StructReaderWideString
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"
#undef ImageView
#undef TemplateView
#undef wstring
#include "Pathfinding/World.h"

namespace SmartData { class Attribute {
public:
    int unk0;
    unsigned int Get();
};

}
class CCArea {
public:
    int unk0;
    SmartData::Attribute field_0x4;
    char pad0[0x580 - 8];
    Resources resources;
    __forceinline bool LoadGrid(Pathfinding::World* world, Gff4::StructReader& reader, void* field, const std::wstring& name) {
        const void* p = &name;
        unsigned int nameId;
        if (*(const unsigned int*)((const char*)p + 0x18) >= 8) nameId = *(const unsigned int*)((const char*)p + 4);
        else nameId = (unsigned int)p + 4;
        unsigned int a = field_0x4.Get();
        unsigned int b = field_0x4.Get();
        int sBuf[4];
        typedef unsigned int* (__thiscall Gff4::StructReader::*ReadStruct)(int*, Gff4::Field*);
        unsigned int* s = (reader.*reinterpret_cast<ReadStruct>(static_cast<Gff4::StructReader (Gff4::StructReader::*)(Gff4::Field*)>(&Gff4::StructReader::GetStructField)))(sBuf, (Gff4::Field*)field);
        return world->AddAreaGrid(b, a, *(Pathfinding::AreaGridBounds*)s, nameId);
    }
    unsigned char LoadPathfindExport(Resources* resource);
};

// FUNCTION: 0x0067D6F0
unsigned char CCArea::LoadPathfindExport(Resources* resource)
{
    bool result = false;
    Resources* res = resource;
    unsigned int size = res->Size();
    int imageStorage[2];
    Gff4::ImageView& image = *(Gff4::ImageView*)imageStorage;
    image.unk0 = (unsigned int)resource->Data();
    image.unk4 = size;
    if (image.unk0 != 0 && size > 0x1c && ((int*)image.unk0)[0] == 0x20464647 && ((int*)image.unk0)[1] == 0x302e3456) {
        Gff4::StructReader reader;
        image.GetRootStructReader(&reader);
        int tvBuf[4];
        void* field = ((Gff4::TemplateView*)reader.GetTemplateView(tvBuf))->FindFieldById(0xbcc);
        if (field != 0) {
            Pathfinding::World* world = *(Pathfinding::World**)((char*)g_clientExoApp + 0x118);
            if (world != 0) {
                this->resources.operator=(*resource);
                result = LoadGrid(world, reader, field, resource->GetName());
            }
        }
    }
    return result;
}

