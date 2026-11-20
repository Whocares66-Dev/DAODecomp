struct Entry { int pad[10]; int value; unsigned char flag; char pad2[3]; };
struct Empty { char value; };
extern Empty DAT_00C3FB74;
extern unsigned DAT_00C3FB78;
int __cdecl FUN_00991B00(int*, int*, Empty*);
// Looks up an entry and returns its value and optional flag.
// FUNCTION: 0x00991B80
int __fastcall FUN_00991B80(int** self, void*, int a, int b, unsigned* out)
{
    if (!(DAT_00C3FB78 & 1)) { DAT_00C3FB78 |= 1; DAT_00C3FB74.value = 0; }
    int key[2] = {a,b};
    int index = FUN_00991B00((int*)self, key, &DAT_00C3FB74);
    if (index != -1) {
        if (out) *out = ((Entry*)*self)[index].flag;
        return ((Entry*)*self)[index].value;
    }
    return 0;
}

