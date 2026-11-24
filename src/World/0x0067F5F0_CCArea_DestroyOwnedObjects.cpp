#include "SmartData/Attribute.h"
#include <vector>
#include "CGameObject.h"
extern void* DAT_00c34d38;
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline T* At(unsigned int i) {
        if (i < this->size()) return &(*this)[i];
        return (T*)&DAT_00c34d38;
    }
    void RemoveAt(unsigned int i);
};
}
class CCArea {
public:
    int pad0[0x5f8/4];
    ECBase::ECDynArray<void*> ownedObjects;
    void DestroyOwnedObjects();
};
// FUNCTION: 0x0067F5F0
void CCArea::DestroyOwnedObjects() {
    while (ownedObjects.size() != 0) {
        CGameObject* obj = (CGameObject*)*ownedObjects.At(0);
        ownedObjects.RemoveAt(0);
        delete obj;
    }
}
