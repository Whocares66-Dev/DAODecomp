// Candidate for 0x004E11F0 TwoDimArrayCache::AddReference. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TwoDimArrayCache {
public:
    void* GetEntry(unsigned int key);
    void* AddReference(unsigned int key);
};

// FUNCTION: 0x004E11F0
void* TwoDimArrayCache::AddReference(unsigned int key)
{
    void* entry = GetEntry(key);
    *(int*)((char*)entry + 8) = *(int*)((char*)entry + 8) + 1;
    return entry;
}
