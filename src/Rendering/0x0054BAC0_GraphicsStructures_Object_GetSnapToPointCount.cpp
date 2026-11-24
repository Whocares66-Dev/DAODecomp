#include <vector>
#include "GraphicsStructures/ObjectNode.h"

// the element range through the vector's own checked iterators
template<class T> __forceinline T* CheckedBegin(ECBase::ECDynArray<T>& v) {
    return v.size()!=0 ? &*v.begin() : 0;
}
template<class T> __forceinline T* CheckedEnd(ECBase::ECDynArray<T>& v) {
    return v.size()!=0 ? &*(v.end()-1)+1 : 0;
}

// FUNCTION: 0x0054BAC0
unsigned GraphicsStructures::Object::GetSnapToPointCount()
{
    if (!snapToPointsBuilt) {
        for (ObjectNode** it=CheckedBegin(rootNode->children); it!=CheckedEnd(rootNode->children); ++it) {
            if ((*it)->GetKind()==0x10)
                reinterpret_cast<std::vector<unsigned>*>(&snapToPointNodes)->push_back(*reinterpret_cast<unsigned*>(it));
        }
        snapToPointsBuilt=true;
    }
    return reinterpret_cast<std::vector<unsigned>*>(&snapToPointNodes)->size();
}
