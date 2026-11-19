namespace std {
template<class T>
struct list {
    void push_back(const T& v);
};
}

class ListQueue {
public:
    void ListRemoveValue(const unsigned int* value);
};

class CameraControllerBase {
public:
    char pad0[0x34];
    std::list<unsigned int> followedObjects;
    void SetObjectFollowed(unsigned int objectId, bool follow);
};

// FUNCTION: 0x007EED00
void CameraControllerBase::SetObjectFollowed(unsigned int objectId, bool follow) {
    std::list<unsigned int>* list = &followedObjects;
    if (follow) {
        list->push_back(objectId);
        return;
    }
    reinterpret_cast<ListQueue*>(list)->ListRemoveValue(&objectId);
}
