int FUN_009B5DE0(char***);
class GASObject {
public:
    char pad0[0x24];
    char** unk24;
    int unk28;
    bool vfunction12(void*, char***, int);
};
class GASArrayObject : public GASObject {
public:
    bool FUN_009B64C0(void*, char***, int);
};
// Checks an array element, or delegates non-index properties to GASObject.
// FUNCTION: 0x009B64C0
bool GASArrayObject::FUN_009B64C0(void* a, char*** b, int c)
{
    int index = FUN_009B5DE0(b);
    if (index >= 0) {
        if (index < unk28 && unk24[index] && *unk24[index] != 0 && *unk24[index] != 1)
            return true;
        return false;
    }
    return GASObject::vfunction12(a, b, c);
}
