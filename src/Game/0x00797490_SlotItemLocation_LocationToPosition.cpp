struct SlotLocationRecord {
    int pad0[2];
    unsigned int unk8;
    unsigned int unkC;
};

class SlotItemLocation {
public:
    void* LocationToPosition(void* outPosition, void* record);
};

// FUNCTION: 0x00797490
void* SlotItemLocation::LocationToPosition(void* outPosition, void* record)
{
    float* __restrict out = (float*)outPosition;
    SlotLocationRecord* rec = (SlotLocationRecord*)record;
    out[0] = (float)rec->unk8;
    unsigned int b = rec->unkC;
    out[1] = (float)b;
    out[2] = 0.0f;
    return outPosition;
}
