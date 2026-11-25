#include "AnimModelLods.h"

// FUNCTION: 0x00A68400
void AnimModelLods::CollectModelFiles(ECBase::ECDynArray<ECBase::ECString>* modelNames)
{
    unsigned int level = 0;
    ECBase::ECDynArray<ECBase::ECString>* outFileNames = lodNames;
    do {
        CollectModelFilesForLevel(modelNames, level, outFileNames, (ECBase::ECDynArray<unsigned int>*)(outFileNames + 4));
        level = level + 1;
        outFileNames = outFileNames + 1;
    } while (level <= 3);
}
