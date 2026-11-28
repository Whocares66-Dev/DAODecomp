class Outer
{
  public:
    void FUN_009C0300(int, int, int, int, int, int);
};
class GASMouseCtorFunction
{
  public:
    void vfunction2(int, int);
};
// FUNCTION: 0x009C06A0
void GASMouseCtorFunction::vfunction2(int a, int b)
{
    ((Outer *)((char *)this - 0x34))->FUN_009C0300(a, b, 0x5f, 0, 0, 0);
}
