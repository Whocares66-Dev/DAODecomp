struct Vector3 {
    float x;
    float y;
    float z;
};

class CResGFF {
public:
    unsigned int ReadFieldDWORD(void* structRef, char* label, int* success, unsigned int defaultValue);
    float ReadFieldFLOAT(unsigned int* structHandle, char* label, int* success, float defaultValue);
};

class CScriptLocation {
public:
    Vector3 position;
    int unk0C;
    Vector3 orientation;
    int unk1C;
    int area;
    unsigned int ReadFromGff(void* gff, unsigned int structId);
};

// FUNCTION: 0x007ABD20
unsigned int CScriptLocation::ReadFromGff(void* gff, unsigned int structId)
{
    unsigned int success;
    CResGFF* res = (CResGFF*)gff;
    unsigned int handle = structId;
    this->area = res->ReadFieldDWORD((void*)handle, "Area", (int*)&success, 0);
    unsigned int ok = success & 1;
    this->orientation.x = res->ReadFieldFLOAT((unsigned int*)handle, "OrientationX", (int*)&success, 0.0f);
    ok &= success;
    this->orientation.y = res->ReadFieldFLOAT((unsigned int*)handle, "OrientationY", (int*)&success, 0.0f);
    ok &= success;
    this->orientation.z = res->ReadFieldFLOAT((unsigned int*)handle, "OrientationZ", (int*)&success, 0.0f);
    ok &= success;
    this->position.x = res->ReadFieldFLOAT((unsigned int*)handle, "PositionX", (int*)&success, 0.0f);
    ok &= success;
    this->position.y = res->ReadFieldFLOAT((unsigned int*)handle, "PositionY", (int*)&success, 0.0f);
    ok &= success;
    this->position.z = res->ReadFieldFLOAT((unsigned int*)handle, "PositionZ", (int*)&success, 0.0f);
    return (volatile unsigned int&)success & ok;
}

