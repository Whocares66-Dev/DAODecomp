class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

#include <CCPlaceable.h>

// FUNCTION: 0x0074CB30
void CCPlaceable::CacheBodyBagAppearanceType(int creature)
{
    if (bodyBagAppearanceType == 0) {
        if (creature == 0)
            creature = g_clientExoApp->GetCreatureById(lootableObjectId);
        if (creature != 0)
            bodyBagAppearanceType = *(unsigned short*)(*(int*)(creature + 0x7b0) + 0x58);
        else
            bodyBagAppearanceType = 0;
    }
}
