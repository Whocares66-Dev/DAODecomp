#pragma pack(push, 4)
struct GASValue { union { unsigned char type; int tag; }; double number; int unkC; void FUN_00983360(); };
#pragma pack(pop)
struct Arg;
struct Object { bool FUN_00920270(Arg*, const char*, GASValue*); };
// Sets the x, y, width, and height properties from rectangle coordinates.
// FUNCTION: 0x009A60A0
void __fastcall FUN_009A60A0(char* self, void*, char* context, double* rect) {
    GASValue value;

    context += 0x78;
    value.number = rect[0]; value.type = 3;
    ((Object*)(self + 0x10))->FUN_00920270((Arg*)context, "x", &value);
    if (value.type >= 5) value.FUN_00983360();
    value.number = rect[1]; value.type = 3;
    ((Object*)(self + 0x10))->FUN_00920270((Arg*)context, "y", &value);
    if (value.type >= 5) value.FUN_00983360();
    value.number = rect[2] - rect[0]; value.type = 3;
    ((Object*)(self + 0x10))->FUN_00920270((Arg*)context, "width", &value);
    if (value.type >= 5) value.FUN_00983360();
    value.number = rect[3] - rect[1]; value.type = 3;
    ((Object*)(self + 0x10))->FUN_00920270((Arg*)context, "height", &value);
    if (value.type >= 5) value.FUN_00983360();
}


