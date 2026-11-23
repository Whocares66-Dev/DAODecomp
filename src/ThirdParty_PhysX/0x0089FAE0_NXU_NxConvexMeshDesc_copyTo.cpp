namespace NXU {
class NxConvexMeshDesc;
class CustomCopy { public: void customCopyTo(void*, void*); };
class NxConvexMeshDesc {
public:
    int pad0[6];
    int unk18;
    int pad1[3];
    int unk28;
    void copyTo(NxConvexMeshDesc* destination, CustomCopy* customCopy);
};
}
// FUNCTION: 0x0089FAE0
void NXU::NxConvexMeshDesc::copyTo(NxConvexMeshDesc* destination, CustomCopy* customCopy) {
    destination->unk18 = unk28;
    customCopy->customCopyTo(destination, this);
}
