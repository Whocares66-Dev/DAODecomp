namespace NXU {
class CustomCopy {
public:
    void customCopyTo(void* destination, const void* source);
};

class SoftBodyMeshDescCopyTarget {
public:
    char pad0[0x18];
    int unk18;
};

class NxSoftBodyMeshDesc : public CustomCopy {
public:
    char pad0[0x28];
    int unk28;
    void copyTo(SoftBodyMeshDescCopyTarget* destination, CustomCopy* copier);
};

// FUNCTION: 0x008A4370
void NxSoftBodyMeshDesc::copyTo(SoftBodyMeshDescCopyTarget* destination, CustomCopy* copier)
{
    destination->unk18 = unk28;
    copier->customCopyTo(destination, this);
}
}
