struct Data
{
    signed char *bytes;
    int pad[3];
    unsigned flags;
};
int __stdcall FUN_0090E7B0(int *value);
struct Object
{
    Data *data;
    int FUN_0097FD20(int index);
};
// FUNCTION: 0x0097FD20
int Object::FUN_0097FD20(int index)
{
    Data *d = data;
    if (d->flags & 0x08000000)
        return d->bytes[index];
    int i = index;
    int value = (int)d->bytes;
    int result;
    do
    {
        result = FUN_0090E7B0(&value);
        --i;
        if (!result)
            return 0;
    } while (i >= 0);
    return result;
}
