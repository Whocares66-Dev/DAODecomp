namespace Multithreading { template<class T> class SynchSafePointer { public: SynchSafePointer(void*); ~SynchSafePointer() { Release(); } void Release(); int unk0; int unk4; }; }
class ResourceHandle { public: ResourceHandle& operator=(const ResourceHandle&); int unk0; };
class Resources { public: static Resources Find(const void*, unsigned int); int Size(); void* Data(); void Release(); ~Resources() { Release(); } void* resource; };
namespace Gff4 { struct StructReader { int a,b,c,d; }; class ImageView { public: void* GetRootStructReader(void*); void* data; unsigned int size; }; }
namespace GraphicsStructures {
class Mesh { public: Mesh(void*, int); char pad[0xac]; };
bool __fastcall ReadMesh(void*, int, Gff4::StructReader, Resources*);
class MeshBuilderGFF { public: virtual ~MeshBuilderGFF(); bool Load(const void*); ResourceHandle MeshBuilderGFF_data; int unk8; void* unk0C; };
}
extern int DAT_00AF046C;
void* operator new(unsigned int);
// FUNCTION: 0x0057F2A0
bool GraphicsStructures::MeshBuilderGFF::Load(const void* resourceName) {
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    bool result = false;
    if (res.resource) {
        Gff4::ImageView iv;
        unsigned int size = res.Size();
        iv.data = res.Data();
        iv.size = size;
        if (iv.data && iv.size > 0x1c && ((int*)iv.data)[0] == 0x20464647 && ((int*)iv.data)[1] == 0x302e3456) {
            MeshBuilderGFF_data = (const ResourceHandle&)Multithreading::SynchSafePointer<int>(new Mesh(unk0C, 1));
            Gff4::StructReader reader;
            iv.GetRootStructReader(&reader);
            result = ReadMesh(this, reader.d, reader, &res);
        }
    }
    return result;
}


