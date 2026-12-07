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
    int moverId;                   // +0x0
    float radius;                  // +0x4
    float height;                  // +0x8
    int modelLodLevel;             // +0xC
    StampVec3 stampPosition;       // +0x10
    char pad_001C[0x4];            // +0x1C unproven
    StampVec3 unk20;               // +0x20
    char pad_002C[0x4];            // +0x2C unproven
    int stampAreaId;               // +0x30
    char pad_0034[0xC];            // +0x34 unproven
    unsigned char stamped;         // +0x40
    char pad_0041[0x3];            // +0x41 unproven
    float stampedRadius;           // +0x44
    unsigned char *stampRecord;             // +0x48
    unsigned char stampRecordSize; // +0x4C
    unsigned char ghost;           // +0x4D
    unsigned char soft;            // +0x4E
    char pad_004F[0x1];            // +0x4F to the end, unproven
    __forceinline float GetRadius() const
    {
        return radius;
    }
};
