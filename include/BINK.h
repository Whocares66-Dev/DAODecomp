#pragma once

// The Bink handle's fields these functions read (binkw32's BINK).
struct BINK
{
    int width;             // +0x0
    int height;            // +0x4
    unsigned frames;       // +0x8
    unsigned frameNum;     // +0xC
    unsigned lastFrameNum; // +0x10
    unsigned frameRate;    // +0x14
    unsigned frameRateDiv; // +0x18
    char pad1C[0xD0 - 0x1C];
    int soundTrackCount; // +0xD0
    char padD4[0x250 - 0xD4];
    int *soundTrackIds; // +0x250
};

// Layout written by BinkGetFrameBuffersInfo and read by the plane texture helpers.
struct BINKFRAMEPLANE
{
    int Allocate;
    void *Buffer;
    unsigned BufferPitch;
};

struct BINKFRAMEBUFFERS
{
    int TotalFrames;
    int YABufferWidth;
    int YABufferHeight;
    int cRcBBufferWidth;
    int cRcBBufferHeight;
    int FrameNum;
    BINKFRAMEPLANE Frames[2][4]; // Y, cR, cB, A per frame
};
