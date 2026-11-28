#pragma once

class AnimationRequest
{
  public:
    AnimationRequest();
    unsigned int animId; // +0x0 own, 1 files; also: int animId (used, 2 files)
    int durationMs;      // +0x4 own, 3 files
    float speed;         // +0x8 own, 3 files
    int flag;            // +0xC own, 3 files
    int state;           // +0x10 own, 3 files
    int counter;         // +0x14 own, 1 files
};
