namespace NXU
{
struct Mesh
{
    int pad[27];
    void *unk6C;
    const char *unk70;
};
class CustomCopy
{
  public:
    void *getConvexMeshFromName(const char *name);
    void customCopyTo(Mesh *dest, Mesh *src);
};
} // namespace NXU
// FUNCTION: 0x008BD100
void NXU::CustomCopy::customCopyTo(Mesh *dest, Mesh *src)
{
    dest->unk6C = getConvexMeshFromName(src->unk70);
}
