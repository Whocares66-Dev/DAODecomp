// Candidate for 0x006C9EF0 LookAt::StartPartClips.

struct PartLookAtController {
    int unk[0x44 / 4];
    void StartClips();
};

struct LookAt {
    char pad0[0x10];
    PartLookAtController eyesController;
    PartLookAtController headController;
    PartLookAtController bodyController;

    void StartPartClips();
};

// FUNCTION: 0x006C9EF0
void LookAt::StartPartClips()
{
    eyesController.StartClips();
    headController.StartClips();
    bodyController.StartClips();
}
