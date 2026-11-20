class RefObj { public: char pad[12]; int unkC; void FUN_009802B0(); };
class RefThingCtor { public: unsigned char tag; int FUN_00982CA0(char*); void* FUN_00983980(RefObj**, void*, int); };
class ScaleformContext { public: int FUN_00934930(void*, int); int FUN_00935650(RefThingCtor*); };
void __cdecl FUN_009333D0(ScaleformContext*, const char*);
// Resolves a movie clip path from an object or a string.
// FUNCTION: 0x00935650
int ScaleformContext::FUN_00935650(RefThingCtor* value) {
    if (value->tag == 7) return value->FUN_00982CA0((char*)this);
    if (value->tag == 5) {
        int result = FUN_00934930(value->FUN_00983980((RefObj**)&value, this, -1), 0);
        RefObj* ref = (RefObj*)value;
        if (--ref->unkC == 0) ref->FUN_009802B0();
        return result;
    }
    FUN_009333D0(this, "Error: Invalid movie clip path; neither string nor object\n");
    return 0;
}
