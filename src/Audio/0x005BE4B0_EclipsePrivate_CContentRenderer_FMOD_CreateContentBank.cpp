#include <windows.h>

namespace EclipsePrivate {
class CContentBank {
public:
    CContentBank();
    virtual ~CContentBank();
    char pad[0x48];
};

class CContentBank_FMOD : public CContentBank {
public:
    CContentBank_FMOD() : unk4C(0) {}
    virtual ~CContentBank_FMOD() {}
    int unk4C;
};

class CContentRenderer_FMOD {
public:
    CContentBank* CreateContentBank();
};
}

// FUNCTION: 0x005BE4B0
EclipsePrivate::CContentBank* EclipsePrivate::CContentRenderer_FMOD::CreateContentBank()
{
    return new CContentBank_FMOD;
}
