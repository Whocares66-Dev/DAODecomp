namespace NXU {
struct Mesh {
    int pad[16];
    const char* name;
};
class CustomCopy {
public:
    void* getConvexMeshFromName(const char* name);
    void customCopyTo(Mesh* dest, Mesh* src);
};
}

// FUNCTION: 0x008BD000
void NXU::CustomCopy::customCopyTo(Mesh* dest, Mesh* src)
{
    dest->name = (const char*)getConvexMeshFromName(src->name);
}
