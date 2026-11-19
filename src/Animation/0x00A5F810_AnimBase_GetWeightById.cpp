class GdaTables {
public:
    static void* GetAnimName(int animId, unsigned char* found);
};

class AnimBase {
public:
    char pad0[0x10];
    unsigned char flags;
    void* sceneInstance;
    float GetWeight(void* name, void* treeName);
    float GetWeightById(int animId, void* treeName);
};

// FUNCTION: 0x00A5F810
float AnimBase::GetWeightById(int animId, void* treeName)
{
    float result = 0.0f;
    if (animId == 0) {
        return result;
    }
    int id = animId;
    *(unsigned char*)&animId = 0;
    void* name = GdaTables::GetAnimName(id, (unsigned char*)&animId);
    if ((char)animId != 0) {
        result = GetWeight(name, treeName);
    }
    return result;
}
