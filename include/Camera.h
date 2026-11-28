#pragma once
// Drafted by tools/gen_headers.py for Camera: verify and fix; every line is
// from what matched files prove.
#include <stddef.h>
class Vec3;

class Camera
{
  public:
    static void *GetCurrentAreaChunkManager(); // 0x0076F720

    char pad_0000[0x70]; // +0x0 nothing proves a field here
    char position[12];   // +0x70, type Vec3 has no real header yet: bytes
};
typedef char Camera_off_position[offsetof(Camera, position) == 0x70 ? 1 : -1];
