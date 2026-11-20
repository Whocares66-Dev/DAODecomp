extern int DAT_00C16DB0[];
extern int DAT_00C15F64[];
// Looks up a table entry for the supplied type.
// FUNCTION: 0x0090C340
bool FUN_0090C340(unsigned type, int* out)
{
    if (type < 0x55) *out = DAT_00C16DB0[type];
    else if (type - 1000 <= 5) *out = DAT_00C15F64[type];
    else *out = 0;
    return *out != 0;
}
