// Candidate for 0x00A62590 MovementParameters::~MovementParameters.

namespace ECMemory {
    void operator_delete(void* p);
}

class MovementParameters {
public:
    int moverId;
    float radius;
    float height;
    int modelLodLevel;
    float stampPosition[4];
    char pad20[0x10];
    int stampAreaId;
    char pad34[0x0C];
    bool stamped;
    char pad41[0x03];
    float stampedRadius;
    void* stampRecord;
    unsigned char stampRecordSize;
    bool ghost;
    bool soft;

    ~MovementParameters();
};

// FUNCTION: 0x00A62590
MovementParameters::~MovementParameters()
{
    if (stampRecord != 0) {
        ECMemory::operator_delete(stampRecord);
        stampRecord = 0;
    }
}
