#pragma once
// SpeedTree: the engine's SpeedTree glue class (the library names its statics SpeedTree::...). Only the members our
// shared code calls are declared here; the class's other members still live in per-file views.
class Quaternion;

class SpeedTree {
public:
    // 0x0052E6D0: a quaternion from x/y/z angles, written through out and returned (cdecl, out first); a helper of
    // SpeedTreeWorld's unit with its own axis statics, distinct from Quaternion::FromYawPitchRoll 0x004EE200
    static Quaternion* QuaternionFromAngles(Quaternion* out, float x, float y, float z);
};
