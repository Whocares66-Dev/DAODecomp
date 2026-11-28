namespace NXU
{
class C_LibraryVisualScenes
{
  public:
    int locateVisualScene(unsigned char *name);
};

class ColladaImport
{
  public:
    int pad0[0x28c / 4];
    C_LibraryVisualScenes *visualScenes;
    int vfunction2(unsigned char *name);
};

// FUNCTION: 0x008D05E0
int ColladaImport::vfunction2(unsigned char *name)
{
    int result = 0;
    if (visualScenes != 0)
        result = visualScenes->locateVisualScene(name);
    return result;
}
} // namespace NXU
