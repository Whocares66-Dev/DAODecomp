namespace NXU {
class CustomCopy;
class NxJointLimitSoftDesc { public: int data[5]; __declspec(noinline) void copyTo(void* destination, CustomCopy* customCopy); };
class NxJointLimitSoftPairDesc { public: NxJointLimitSoftDesc low, high; void copyTo(void* destination, CustomCopy* customCopy); };
__declspec(noinline) void NxJointLimitSoftDesc::copyTo(void* destination, CustomCopy* customCopy) { *(int*)destination = 1; }
}
// FUNCTION: 0x008A2480
void NXU::NxJointLimitSoftPairDesc::copyTo(void* destination, CustomCopy* customCopy) {
    low.copyTo(destination, customCopy);
    high.copyTo((char*)destination + 0x10, customCopy);
}

