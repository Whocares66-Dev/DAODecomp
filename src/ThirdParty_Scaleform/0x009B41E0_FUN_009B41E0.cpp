class ScaleformStringRef
{
  public:
    int GetLengthCached();
};
void __fastcall FUN_009808A0(int *);
void __fastcall FUN_00983360(void *);
class GASObject
{
  public:
    bool vfunction14(int *, int *, unsigned char *);
    char pad[0x20];
};
class GASStringObject : public GASObject
{
  public:
    bool FUN_009B41E0(int *, int *, unsigned char *);
};
// Checks a string property and supplies its length when needed.
// FUNCTION: 0x009B41E0
bool GASStringObject::FUN_009B41E0(int *a, int *b, unsigned char *out)
{
    int *p = (int *)(*a + 0x238);
    bool eq;
    if (((unsigned char *)a)[4] > 6)
        eq = *p == *b;
    else
    {
        if (((int *)*b)[2] == 0)
            FUN_009808A0((int *)*b);
        eq = ((int *)*p)[2] == ((int *)*b)[2];
    }
    if (eq)
    {
        if (!GASObject::vfunction14(a, b, out) || *out == 10)
        {
            int n = ((ScaleformStringRef *)((char *)this + 0x20))->GetLengthCached();
            if (*out >= 5)
                FUN_00983360(out);
            *out = 4;
            *(int *)(out + 4) = n;
        }
        return true;
    }
    if (GASObject::vfunction14(a, b, out))
        return true;
    return false;
}
