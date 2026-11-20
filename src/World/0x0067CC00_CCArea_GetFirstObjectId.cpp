void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    int size() const { return first == 0 ? 0 : (((int)last - (int)first) >> 2); }
    T& GetFirst() {
        if (first != 0 && size() != 0) {
            if (!(0u < (unsigned)size())) {
                _invalid_parameter_noinfo();
            }
            return *first;
        }
        return s_default;
    }
    static T s_default;
};
}

class CCArea {
public:
    char pad0[0x694];
    ECBase::ECDynArray<unsigned int> objectIds;
    int pad1[0x14 / 4];
    int objectCursor;

    int GetFirstObjectId(unsigned int* outId);
};

// FUNCTION: 0x0067CC00
int CCArea::GetFirstObjectId(unsigned int* outId)
{
    objectCursor = 0;
    if (objectIds.size() == 0) {
        return 0;
    }
    *outId = objectIds.GetFirst();
    return 1;
}
