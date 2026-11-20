// Candidate for 0x00916AE0 FUN_00916AE0. Check: python tools/daocheck.py <this file>
// Same shape as AnimBase::HasSceneInstance: load a pointer at +0x10, compare with zero.

class GZLibFile {
public:
    char pad0[0x10];
    void* GFileConstants;
    bool vfunction3();
};

// FUNCTION: 0x00916AE0
bool GZLibFile::vfunction3()
{
    return GFileConstants != 0;
}
