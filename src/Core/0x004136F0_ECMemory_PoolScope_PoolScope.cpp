// Candidate for 0x004136F0 ECMemory::PoolScope::~PoolScope. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {

void PopPoolId(unsigned int id);

class PoolScope {
public:
    unsigned int poolId;
    ~PoolScope();
};

}

// FUNCTION: 0x004136F0
ECMemory::PoolScope::~PoolScope()
{
    ECMemory::PopPoolId(this->poolId);
}
