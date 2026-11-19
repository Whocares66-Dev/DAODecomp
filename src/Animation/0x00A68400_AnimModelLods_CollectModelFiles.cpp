// Candidate for 0x00A68400 AnimModelLods::CollectModelFiles.

class AnimModelLods {
public:
    char pad0[0xb4];
    int unkB4;
    void CollectModelFilesForLevel(void* modelNames, unsigned int level, void* outFileNames, void* outHashes);
    void CollectModelFiles(void* modelNames);
};

// FUNCTION: 0x00A68400
void AnimModelLods::CollectModelFiles(void* modelNames)
{
    unsigned int level = 0;
    char* outFileNames = pad0 + 0x34;
    do {
        CollectModelFilesForLevel(modelNames, level, outFileNames, outFileNames + 0x40);
        level = level + 1;
        outFileNames = outFileNames + 0x10;
    } while (level <= 3);
}
