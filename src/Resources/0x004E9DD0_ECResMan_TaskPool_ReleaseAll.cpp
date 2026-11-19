namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
    T* first;
    T* last;
    T* end;
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
};
}

namespace std {
template<class T>
class vector {
public:
    static T s_default;
};
}

namespace ECResMan {

class TaskPool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<unsigned int> items;
    unsigned int count;
    void Release(void* taskRef);
    void ReleaseAll();
};

// FUNCTION: 0x004E9DD0
void TaskPool::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int* ref;
            if (i < items.size()) {
                ref = items.first + i;
            } else {
                ref = &std::vector<unsigned int>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

}
