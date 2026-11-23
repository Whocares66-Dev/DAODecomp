#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace std {
template<> class vector<unsigned int, allocator<unsigned int> > {
public:
    int pad[4];
    void push_back(const unsigned int& v);
};
}


extern ECBase::ECString g_emptyString;
void* operator new(unsigned int size);
void operator delete(void* p);

namespace GraphicsStructures {
class SpeedTreeLibrary;
class SpeedTreeModel {
public:
    SpeedTreeModel(unsigned int id, SpeedTreeLibrary* lib);
    virtual ~SpeedTreeModel();
    bool LoadTree(const ECBase::ECString& name, void* speedWind, float width, float height);
    int pad[(0xd60 - 4) / 4];
};

class SpeedTreeLibrary {
public:
    virtual ~SpeedTreeLibrary();
    int winds[5];
    int pad1[(0x1f4 - 0x18) / 4];
    std::vector<unsigned int> models;
    int pad2[(0x214 - 0x204) / 4];
    unsigned char flags : 1;
    unsigned char rest : 7;
    void* FindModelByName(const ECBase::ECString& name);
    bool AddTree(ECBase::ECString& sptName, float size, float sizeVariance);
    __forceinline bool AddModel(SpeedTreeModel* m, unsigned int handle, ECBase::ECString& sptName, float size, float sizeVariance) {
        if (m->LoadTree(sptName, winds, size, sizeVariance)) {
            models.push_back(handle);
            return true;
        }
        ::delete m;
        return false;
    }
};
}

// FUNCTION: 0x00536D30
bool GraphicsStructures::SpeedTreeLibrary::AddTree(ECBase::ECString& sptName, float size, float sizeVariance) {
    static unsigned int s_nextModelId;
    int len = sptName.size();
    if (len != 0) {
        if (!(sptName == g_emptyString)) {
            if (FindModelByName(sptName) == 0 && flags) {
                SpeedTreeModel* m = new SpeedTreeModel(s_nextModelId, this);
                s_nextModelId++;
                return AddModel(m, (unsigned int)m, sptName, size, sizeVariance);
            }
        }
    }
    return false;
}
