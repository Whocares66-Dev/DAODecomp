namespace NXU
{
class C_LibraryVisualScenes
{
  public:
    int locateNode(unsigned char *name);
};
class ColladaImport
{
  public:
    int pad0[0x28c / 4];
    C_LibraryVisualScenes *visualScenes;
    int vfunction5(unsigned char *name);
};
// FUNCTION: 0x008D0660
int ColladaImport::vfunction5(unsigned char *name)
{
    int result = 0;
    if (visualScenes)
        result = visualScenes->locateNode(name);
    return result;
}
} // namespace NXU
