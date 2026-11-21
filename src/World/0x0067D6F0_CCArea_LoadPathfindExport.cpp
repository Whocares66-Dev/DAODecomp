namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

namespace Gff4 {
class StructReader {
public:
    int pad[4];
    void* GetTemplateView(int* out);
    unsigned int* GetStructField(int* out, void* field);
};
class ImageView {
public:
    int* data;
    unsigned int size;
    void GetRootStructReader(StructReader* out);
};
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
}

namespace Pathfinding {
struct AreaGridBounds {
    unsigned int v[4];
};
class World {
public:
    bool AddAreaGrid(unsigned int areaId, unsigned int arg2, AreaGridBounds bounds, unsigned int arg7);
};
}

class Resources {
public:
    unsigned int Size();
    void* Data();
    Resources* operator=(Resources* other);
    std::wstring GetName();
};

namespace SmartData { class Attribute {
public:
    int unk0;
    unsigned int Get();
};

}
struct CClientExoApp {
    char pad[0x118];
    Pathfinding::World* pathfindingWorld;
};
extern CClientExoApp* g_clientExoApp;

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
        unsigned int* s = reader.GetStructField(sBuf, field);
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
    Gff4::ImageView image;
    image.data = (int*)resource->Data();
    image.size = size;
    if (image.data != 0 && size > 0x1c && image.data[0] == 0x20464647 && image.data[1] == 0x302e3456) {
        Gff4::StructReader reader;
        image.GetRootStructReader(&reader);
        int tvBuf[4];
        void* field = ((Gff4::TemplateView*)reader.GetTemplateView(tvBuf))->FindFieldById(0xbcc);
        if (field != 0) {
            Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
            if (world != 0) {
                this->resources.operator=(resource);
                result = LoadGrid(world, reader, field, resource->GetName());
            }
        }
    }
    return result;
}

