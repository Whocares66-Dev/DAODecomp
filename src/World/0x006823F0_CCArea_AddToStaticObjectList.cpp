// Candidate for 0x006823F0 CCArea::AddToStaticObjectList.

namespace ECBase {
template<class T>
struct ECDynArray {
    int VectorIndexOf(T* value);
    void push_back(T* value);
};
}

class CCArea {
public:
    char pad0[0x670];
    ECBase::ECDynArray<unsigned int> staticObjectIds;
    void AddToStaticObjectList(unsigned int id);
};

// FUNCTION: 0x006823F0
void CCArea::AddToStaticObjectList(unsigned int id)
{
    ECBase::ECDynArray<unsigned int>* ids = &staticObjectIds;
    if (ids->VectorIndexOf(&id) == -1)
    {
        ids->push_back(&id);
    }
}
