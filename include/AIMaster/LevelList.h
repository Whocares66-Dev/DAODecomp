#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <vector>
namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    __forceinline ECDynArray(unsigned int count) : std::vector<T>(count) {}
    static T s_default;
    __forceinline T& operator[](unsigned pos) {
        if (pos < this->size()) return std::vector<T>::operator[](pos);
        return s_default;
    }
};
}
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
