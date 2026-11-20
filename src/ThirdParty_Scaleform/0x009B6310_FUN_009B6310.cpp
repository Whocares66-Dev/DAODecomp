#include <ctype.h>
struct Value;
class GASObject { public: bool FUN_0099CD30(Value*, unsigned*); };
class FUN_009B6000_Obj { public: void FUN_009B6000(int, unsigned char*); };
class GASArrayObject : public GASObject { public: bool FUN_009B6310(Value*, char***); };
int FUN_009B5DE0(char***);
class GASValue { public: unsigned int tag; int a, b, c; void FUN_00983360(); };
// Looks up a numeric key as an array index, otherwise delegates to GASObject.
// FUNCTION: 0x009B6310
bool GASArrayObject::FUN_009B6310(Value* value, char*** key) {
    if (((unsigned*)*key)[5] > 0 && isdigit(***key)) {
        int index = FUN_009B5DE0(key);
        if (index >= 0) {
        GASValue result;
        *(unsigned char*)&result.tag = 0;
        ((FUN_009B6000_Obj*)((char*)this - 16))->FUN_009B6000(index, (unsigned char*)&result.tag);
        if (*(unsigned char*)&result.tag >= 5) result.FUN_00983360();
        return true;
        }
        return false;
    }
    return GASObject::FUN_0099CD30(value, (unsigned*)key);
}


