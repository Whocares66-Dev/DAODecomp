#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T>
class ECList {
public:
    void** ListFrontOrDefault(void* it);
    void** GetNext_0xC(void* it);
private:
    int pad0[0x14];
};
}

namespace std {
struct _Tree_iterator_stub { int node; int pad; };
template<> pair<_Tree_iterator_stub, bool>::pair();

}

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    bool ReleaseSourceRef(void* source);
    bool ReleaseSource(void* param_1);
private:
    int pad0;
    ECBase::ECList<int> list;
};
}

// FUNCTION: 0x004C80F0
bool ECResMan::ResMan::ReleaseSource(void* param_1) {
    bool released = false;
    std::pair<std::_Tree_iterator_stub, bool> it;
    if (Lock(0) == true) {
        void* source = *list.ListFrontOrDefault(&it);
        if (it.second) {
            while (true) {
                bool eq = ((ECBase::ECString*)((char*)source + 4))->operator==(*(const ECBase::ECString*)param_1);
                if (eq && *((char*)source + 0x68) == 0) {
                    ReleaseSourceRef(source);
                    released = true;
                    break;
                }
                source = *list.GetNext_0xC(&it);
                if (!it.second) break;
            }
        }
        Unlock();
    }
    return released;
}



