namespace NXU {
struct CustomCopy {
    void customCopyFrom(void* a, void* b);
};
struct NxConvexMeshDesc {
    int pad[10];
    void copyFrom(NxConvexMeshDesc* src, CustomCopy* copy);
};
}
// FUNCTION: 0x0089FAC0 NXU::NxConvexMeshDesc::copyFrom
void NXU::NxConvexMeshDesc::copyFrom(NxConvexMeshDesc* src, CustomCopy* copy) {
    *(int*)((char*)this + 0x28) = *(int*)((char*)src + 0x18);
    copy->customCopyFrom(this, src);
}
