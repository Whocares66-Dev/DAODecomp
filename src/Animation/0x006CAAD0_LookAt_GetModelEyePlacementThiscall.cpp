// Candidate for 0x006CAAD0 LookAt::GetModelEyePlacementThiscall.

struct LookAt {
    static int __cdecl GetModelEyePlacement(void *cfg, void *model, void *outPos, void *outRot, void *outUp, void *aimInfo);
    unsigned char GetModelEyePlacementThiscall(void *a1, void *a2, void *a3, void *a4, void *a5);
};

// FUNCTION: 0x006CAAD0
unsigned char LookAt::GetModelEyePlacementThiscall(void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int r = GetModelEyePlacement(this, a1, a2, a3, a4, a5);
    return (unsigned char)r;
}
