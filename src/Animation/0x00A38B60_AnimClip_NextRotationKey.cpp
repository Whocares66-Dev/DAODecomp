// Candidate for 0x00A38B60 AnimClip::NextRotationKey. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimClip {
public:
    static void* NextRotationKey(void* key);
};

// FUNCTION: 0x00A38B60
void* AnimClip::NextRotationKey(void* key)
{
    return (void*)((int)key + 0x14);
}
