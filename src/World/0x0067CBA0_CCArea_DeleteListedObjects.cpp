void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
struct ECDynArray {
    T* first;
    T* last;
    static T s_default;

    int size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    T& front() {
        if (!empty()) return (*this)[0];
        return s_default;
    }
    T& operator[](unsigned int i) {
        if (!(i < (unsigned int)size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CCArea {
public:
    int pad0[0x674 / 4];
    ECBase::ECDynArray<unsigned int> mobileObjectIds;

    void DeleteObjectById(unsigned int id);
    void DeleteListedObjects();
};

// FUNCTION: 0x0067CBA0
void CCArea::DeleteListedObjects()
{
    while (!mobileObjectIds.empty()) {
        DeleteObjectById(mobileObjectIds.front());
    }
}
