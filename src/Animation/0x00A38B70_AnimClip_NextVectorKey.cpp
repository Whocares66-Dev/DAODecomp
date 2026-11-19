// Candidate for 0x00A38B70 AnimClip::NextVectorKey. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimClip {
public:
    static void* NextVectorKey(void* key);
};

// FUNCTION: 0x00A38B70
void* AnimClip::NextVectorKey(void* key)
{
    return (void*)((int)key + 0x10);
}
