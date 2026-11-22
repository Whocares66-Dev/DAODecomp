// Candidate for 0x00618A00 LodManager::~LodManager.

#include "ILodRecycler.h"  // verified class header (tools/adopt.py)
#include "LodBand.h"  // verified class header (tools/adopt.py)

// Matches the empty base destructor in Rendering/ILodRecycler.cpp.
inline ILodRecycler::~ILodRecycler() {}
namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}



class LodManager : public ILodRecycler {
public:
    char pad0[0x2c - 4];
    std::vector<void*> lists[3];
    LodBand bands[4];
    std::vector<void*> tail;
    virtual ~LodManager();
    virtual bool AcquireObject(unsigned int level, unsigned int id);
    virtual void ReleaseObject(unsigned int level, unsigned int id);
};

// FUNCTION: 0x00618A00
LodManager::~LodManager()
{
}
