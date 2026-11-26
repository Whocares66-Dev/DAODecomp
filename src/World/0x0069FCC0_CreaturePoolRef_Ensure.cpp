#include "CreaturePool.h"  // verified class header (tools/adopt.py)
namespace std {

}



class CreaturePoolRef {
public:
    CreaturePool* pool;
    void Ensure(const ECBase::ECString& name);
};

// FUNCTION: 0x0069FCC0
void CreaturePoolRef::Ensure(const ECBase::ECString& name)
{
    if (pool == 0) {
        pool = new CreaturePool(name);
    }
}
