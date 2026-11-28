struct GASValue
{
    union {
        int word;
        unsigned char type;
    };
    union {
        int data;
        unsigned char value;
    };
    int rest[2];
    void FUN_00983360();
    unsigned char FUN_00982F20(int);
};
struct FUN_00982E40
{
    int pad[6];
    int unk18;
    void Run(const char *, int, int);
};
bool __fastcall FUN_00982E20(void *, void *, int);
struct Args
{
    int unk0;
    GASValue *result;
    char *object;
    int pad[3];
    int context;
};
typedef GASValue *(__thiscall *GetValue)(void *, GASValue *);
// Converts the wrapped Boolean value and stores it in the result.
// FUNCTION: 0x009B9270
void FUN_009B9270(Args *args)
{
    if (!((bool(__thiscall *)(void *, int))FUN_00982E20)(args, 10))
    {
        ((FUN_00982E40 *)args)->Run("Boolean", 0, 0);
        return;
    }
    GASValue temp;
    void *object = args->object ? args->object - 16 : 0;
    unsigned char b = (*(GetValue **)object)[2](object, &temp)->FUN_00982F20(args->context);
    GASValue *result = args->result;
    result->FUN_00983360();
    result->value = b;
    result->type = 2;
    if (temp.type >= 5)
        temp.FUN_00983360();
}
