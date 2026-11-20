#include <string.h>
struct FUN_0090F390_Object {
    void FUN_0090F390(int);
    void FUN_0090F610(const char*, unsigned);
    int pad[5];
    unsigned short unk14;
    unsigned short unk16;
};
struct FUN_009A01D0_Object {
    int pad[5];
    FUN_0090F390_Object unk14;
    void FUN_009A01D0(const char*, unsigned);
};
// Replaces the string contents and sets its flag.
// FUNCTION: 0x009A01D0
void FUN_009A01D0_Object::FUN_009A01D0(const char* s, unsigned n) {
    if (n == (unsigned)-1) n = strlen(s);
    unk14.FUN_0090F390(0);
    unk14.FUN_0090F610(s, n);
    unk14.unk16 |= 0x100;
}
