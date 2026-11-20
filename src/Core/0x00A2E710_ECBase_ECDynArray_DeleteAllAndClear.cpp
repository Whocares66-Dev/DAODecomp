#include <vector>
class RIMTree { public: ~RIMTree(); };
namespace ECMemory { void __cdecl operator_delete(void* p); }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    void DeleteAll(bool erase);
};
}
// FUNCTION: 0x00A2E710
void ECBase::ECDynArray<RIMTree*>::DeleteAll(bool erase)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        RIMTree* p = (RIMTree*)(*this)[i];
        if (p != 0) {
            p->~RIMTree();
            ECMemory::operator_delete(p);
        }
    }
    if (erase) {
        clear();
        std::vector<void*>().swap(*this);
    } else {
        resize(0, 0);
    }
}
