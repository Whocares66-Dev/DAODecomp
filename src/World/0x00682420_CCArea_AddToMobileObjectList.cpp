namespace ECBase {
template<class T> class ECDynArray {
public:
    int VectorIndexOf(T* value);
    void push_back(T* value);
};
}

class CCArea {
public:
    int pad0[0x680 / 4];
    ECBase::ECDynArray<unsigned int> mobileObjectIds;
    void AddToMobileObjectList(unsigned int objectId);
};

// FUNCTION: 0x00682420
void CCArea::AddToMobileObjectList(unsigned int objectId)
{
    if (mobileObjectIds.VectorIndexOf(&objectId) == -1) {
        mobileObjectIds.push_back(&objectId);
    }
}
