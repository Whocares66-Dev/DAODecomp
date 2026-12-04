#pragma once

class AnimationRequest
{
  public:
    AnimationRequest();
    unsigned int animId; // +0x0
    int durationMs;      // +0x4
    float speed;         // +0x8
    int flag;            // +0xC
    int state;           // +0x10
    int counter;         // +0x14
};
