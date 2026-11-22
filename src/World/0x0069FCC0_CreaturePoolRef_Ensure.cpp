#include "CreaturePool.h"  // verified class header (tools/adopt.py)
namespace std {

}



class CreaturePoolRef {
public:
    CreaturePool* pool;
    void Ensure(const std::wstring& name);
};

// FUNCTION: 0x0069FCC0
void CreaturePoolRef::Ensure(const std::wstring& name)
{
    if (pool == 0) {
        pool = new CreaturePool(name);
    }
}
