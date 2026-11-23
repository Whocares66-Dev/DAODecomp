namespace NXU {
class Vec3Like { public: __declspec(noinline) void copyTo(void* destination, int customCopy); };
class NxJointLimitPairDesc { public: Vec3Like low; int pad[3]; Vec3Like high; void copyTo(void* destination, int customCopy); };
__declspec(noinline) void Vec3Like::copyTo(void* destination, int customCopy) { *(int*)destination = 1; }
}
// FUNCTION: 0x008A2AC0
void NXU::NxJointLimitPairDesc::copyTo(void* destination, int customCopy) {
    low.copyTo(destination, customCopy);
    high.copyTo((char*)destination + 0xc, customCopy);
}

