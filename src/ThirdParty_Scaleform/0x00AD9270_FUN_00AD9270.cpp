extern int DAT_C3FC3C;
class GFxVertexInterface
{
  public:
    static int vftable;
};

// FUNCTION: 0x00AD9270
void FUN_00AD9270()
{
    DAT_C3FC3C = (int)&GFxVertexInterface::vftable;
}
