struct FeslThing { void slot0(); void slot1(int, int, const char*); int FUN_0041E5B0(int a, int b, int c); };
struct FeslState { int pad[0x35]; FeslThing* thing; };
extern FeslState* DAT_00C1D9E4;

// FUNCTION: 0x0041E7E0
int FUN_0041E7E0(int a, int b, int c)
{
    FeslThing* thing = DAT_00C1D9E4->thing;
    if (thing)
        return thing->FUN_0041E5B0(a, b, c);
    return -1;
}
