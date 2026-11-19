// Candidate for 0x00A62830 MovementParameters::MovementParameters

struct StampVec3 {
    float x;
    float y;
    float z;
    StampVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class MovementParameters {
public:
    int moverId;
    float radius;
    float height;
    int modelLodLevel;
    StampVec3 stampPosition;
    int pad1C;
    StampVec3 unk20;
    int pad2C;
    int stampAreaId;
    char pad34[0x0C];
    bool stamped;
    char pad41[0x03];
    float stampedRadius;
    void* stampRecord;
    unsigned char stampRecordSize;
    bool ghost;
    bool soft;

    MovementParameters();
};

// FUNCTION: 0x00A62830
MovementParameters::MovementParameters()
    : moverId(-1), radius(0.0f), height(0.5f), modelLodLevel(-1),
      stampAreaId(-1), stampedRadius(0.0f)
{
    stamped = false;
    stampRecord = 0;
    stampRecordSize = 0;
    ghost = false;
    soft = false;
}
