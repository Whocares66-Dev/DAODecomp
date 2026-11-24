#include <windows.h>
#include "Resources.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointerList.h"  // verified class header (tools/adopt.py)

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}



class ECObj {
public:
    virtual ~ECObj() {}
};

class ModelAnimationArray {
public:
    ~ModelAnimationArray() {
        int* p = ptr;
        if (p != 0) {
            if (p[-1] != 0) {
                delete[] (ECObj*)p;
            } else {
                ::operator delete(p - 1);
            }
        }
    }
    int* ptr;
};

namespace Animation {
class ModelAnimation : public Multithreading::SynchSafePointerList<ModelAnimation>, public Graphics::IMemoryFootprint, public virtual Multithreading::SynchSafePointerListBase {
public:
    virtual ~ModelAnimation();
    virtual void GetMemoryFootprint(int* bytes, int* other);
    int pad8;
    ECBase::ECString name;
    char pad28[8];
    Resources r30;
    Resources r34;
    char pad38[0x10];
    ModelAnimationArray unk48;
    int unk4C;
};
}

// FUNCTION: 0x00816870
Animation::ModelAnimation::~ModelAnimation()
{
}
