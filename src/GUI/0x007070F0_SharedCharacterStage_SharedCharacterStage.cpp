#include "SharedCharacterStage.h"
#include "CClientExoApp.h"
#include "ModuleResourceManager.h"

template<> void std::vector<unsigned int>::_Tidy() throw();

// FUNCTION: 0x007070F0
SharedCharacterStage::~SharedCharacterStage()
{
    reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(&objects)->Clear(false);
    DestroyContents();
    RIMTreeManager* mrm = g_clientExoApp->moduleResourceManager;
    if (mrm->rootTree != 0) {
        void* key = resRefAttribute.GetValueAddress();
        RIMTree* node = mrm->FindNode(key);
        if (node != 0) {
            RIMTree* tree = node->parent;
            mrm->Unload(tree);
            mrm->Update(0.0f);
        }
    }
}
