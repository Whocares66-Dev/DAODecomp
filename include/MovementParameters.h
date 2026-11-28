#pragma once

struct StampVec3
{
    float x;
    float y;
    float z;
    StampVec3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
};

class MovementParameters
{
  public:
    ~MovementParameters();
    MovementParameters();
    int moverId;                   // +0x0 own, 4 files [type?]; also: int moverId (used, 1 files),
                                   // int unk0 (used, 1 files), ? unk0 (used, 1 files)
    float radius;                  // +0x4 own, 7 files; also: float unk4 (used, 1 files)
    float height;                  // +0x8 own, 3 files
    int modelLodLevel;             // +0xC own, 3 files; also: int unk0C (used, 2 files)
    StampVec3 stampPosition;       // +0x10 own, 2 files [width from tsv]; also:
                                   // float[4] stampPosition (own, 1 files), StampVec4
                                   // stampPosition (used, 1 files), AlignedVec4
                                   // stampPosition (used, 1 files)
    char pad_001C[0x4];            // +0x1C unproven
    StampVec3 unk20;               // +0x20 own, 2 files [width from tsv]
    char pad_002C[0x4];            // +0x2C unproven
    int stampAreaId;               // +0x30 own, 4 files
    char pad_0034[0xC];            // +0x34 unproven
    unsigned char stamped;         // +0x40 own, 5 files; also: unsigned char stamped
                                   // (used, 1 files)
    char pad_0041[0x3];            // +0x41 unproven
    float stampedRadius;           // +0x44 own, 5 files
    void *stampRecord;             // +0x48 own, 6 files
    unsigned char stampRecordSize; // +0x4C own, 5 files; also: bool unk4C (used, 1 files),
                                   // uint8_t stampRecordSize (structs.csv, 1 files)
    unsigned char ghost;           // +0x4D own, 4 files; also: unsigned char ghost (used, 1 files)
    unsigned char soft;            // +0x4E own, 4 files; also: unsigned char soft (used, 1 files)
    char pad_004F[0x1];            // +0x4F to the end, unproven
    __forceinline float GetRadius() const
    {
        return radius;
    }
};
