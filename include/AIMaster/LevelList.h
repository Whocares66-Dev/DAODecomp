#pragma once
#include "ECBase/ECDynArray.h"
#include <vector>
struct Core {
    template<class T> static bool __stdcall VectorContains(T* value);
    template<class T> void VectorRemoveValue(void* value);
    template<class T> int VectorIndexOf(T* value);
    template<class T> void VectorPushBack(void* value);
};
class CCObject;
namespace AIMaster {
class LevelList : public Core {
public:
    LevelList();
    CCObject* NextObject();
    int Remove(unsigned int objectId);
    int AddUnique(unsigned int objectId);
    ECBase::ECDynArray<unsigned int> objectIds;
    int cursor;
};
}
