#include "AnimModelLods.h"

struct Core {
    template<class T> void VectorClear(char c);
};

// FUNCTION: 0x00A68100
void AnimModelLods::CollectModelFilesForLevel(ECBase::ECDynArray<ECBase::ECString>* names, unsigned int level, ECBase::ECDynArray<ECBase::ECString>* files, ECBase::ECDynArray<unsigned int>* hashes)
{
    files->Clear(false);
    ((Core*)hashes)->VectorClear<unsigned int>(0);
    ECBase::ECString local;
    for (unsigned int i = 0; i < names->size(); ++i) {
        const ECBase::ECString* p;
        if (names->RawFirstRef() == 0 || i >= (unsigned int)(names->RawLastRef() - names->RawFirstRef())) {
            p = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        } else {
            p = &(*(ECBase::ECString* volatile*)&names->RawFirstRef())[i];
        }
        unsigned int h = ModelFileForLevel((ECBase::ECString*)p, level, &local);
        if (local.size() > 0) {
            files->push_back(local);
            hashes->push_back(h);
        }
    }
}
