// Candidate for 0x00A5C830 AnimBase::HasSceneInstance. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimBase {
public:
    char pad0[0x14];
    void* sceneInstance;
    bool HasSceneInstance();
};

// FUNCTION: 0x00A5C830
bool AnimBase::HasSceneInstance()
{
    return sceneInstance != 0;
}
