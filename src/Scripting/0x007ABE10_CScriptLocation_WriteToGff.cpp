struct Vec3 {
    float x, y, z;
};

class CResGFF {
public:
    int WriteFieldDWORD(void* structRef, unsigned int value, const char* label);
    int WriteFieldFLOAT(void* structRef, float value, const char* label);
};

class CScriptLocation {
public:
    Vec3 position;
    int unk0C;
    Vec3 orientation;
    int unk1C;
    int area;
    unsigned int WriteToGff(void* gff, void* gffStruct);
};

// FUNCTION: 0x007ABE10
unsigned int CScriptLocation::WriteToGff(void* gff, void* gffStruct)
{
    CResGFF* g = (CResGFF*)gff;
    int s = g->WriteFieldDWORD(gffStruct, area, "Area") & 1;
    s &= g->WriteFieldFLOAT(gffStruct, orientation.x, "OrientationX");
    s &= g->WriteFieldFLOAT(gffStruct, orientation.y, "OrientationY");
    s &= g->WriteFieldFLOAT(gffStruct, orientation.z, "OrientationZ");
    s &= g->WriteFieldFLOAT(gffStruct, position.x, "PositionX");
    s &= g->WriteFieldFLOAT(gffStruct, position.y, "PositionY");
    return g->WriteFieldFLOAT(gffStruct, position.z, "PositionZ") & s;
}
