class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCPlaceable {
public:
    char pad0[0x664];
    unsigned int lootableObjectId;
    unsigned short bodyBagAppearanceType;
    void CacheBodyBagAppearanceType(int creature);
};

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
