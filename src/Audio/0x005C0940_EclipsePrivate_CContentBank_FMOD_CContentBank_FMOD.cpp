// Candidate for 0x005C0940 EclipsePrivate::CContentBank_FMOD::~CContentBank_FMOD. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual void GetMemoryUsedKB();
    virtual void GetGroupProperty();
};

class CContentBank_FMOD : public CContentBank {
public:
    virtual ~CContentBank_FMOD();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual void GetMemoryUsedKB();
    virtual void GetGroupProperty();
    void Unload();
};
}

// FUNCTION: 0x005C0940
EclipsePrivate::CContentBank_FMOD::~CContentBank_FMOD()
{
    Unload();
}
