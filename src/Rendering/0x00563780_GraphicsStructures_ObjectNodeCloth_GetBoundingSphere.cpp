namespace GraphicsStructures
{
class ObjectNodeCloth
{
  public:
    char pad0[0x450];
    int unk450;
    int *GetBoundingSphere();
};
} // namespace GraphicsStructures
// FUNCTION: 0x00563780
int *GraphicsStructures::ObjectNodeCloth::GetBoundingSphere()
{
    return &unk450;
}
