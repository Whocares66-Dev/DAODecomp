#pragma once

class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    static bool __cdecl Equals(const Vector3* a, const Vector3* b);
};

class CScriptLocation {
public:
    Vector3 position;
    int unk0C;
    Vector3 orientation;
    int unk1C;
    int area;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    CScriptLocation& operator=(const CScriptLocation& src);
    int Equals(const CScriptLocation* other) const;
    CScriptLocation();
    unsigned int ReadFromGff(void* gff, unsigned int structId);
    unsigned int WriteToGff(void* gff, void* gffStruct);
};

