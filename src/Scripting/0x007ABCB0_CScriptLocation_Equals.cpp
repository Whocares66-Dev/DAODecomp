class Vector3 {
public:
    float x;
    float y;
    float z;
    static bool __cdecl Equals(const Vector3* a, const Vector3* b);
};

class CScriptLocation {
public:
    Vector3 position;
    int unk0C;
    Vector3 orientation;
    int unk1C;
    int area;
    int Equals(const CScriptLocation* other) const;
};

// FUNCTION: 0x007ABCB0
int CScriptLocation::Equals(const CScriptLocation* other) const
{
    if (area == other->area) {
        if (Vector3::Equals(&orientation, &other->orientation)) {
            if (Vector3::Equals(&position, &other->position)) {
                return 1;
            }
        }
    }
    return 0;
}
