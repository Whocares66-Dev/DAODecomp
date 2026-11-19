class ScriptBackend {
public:
    int pad0;
    int buf4;
    int pad8[3];
    unsigned int unk14;
    unsigned int unk18;
    __forceinline int* CStr() { return (unk18 >= 8) ? *(int**)&buf4 : &buf4; }
    float ForScript_StringToFloat();
};

double FUN_008E84B5(int* begin, int* endPtr);

// FUNCTION: 0x004C09D0
float ScriptBackend::ForScript_StringToFloat()
{
    int end = (int)CStr() + unk14 * 2;
    float f = (float)FUN_008E84B5(CStr(), &end);
    return f;
}
