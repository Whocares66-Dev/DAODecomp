// Candidate for 0x005D2B20 CRoom::DeleteObjectTasks.

namespace Core {
struct Base {
    __declspec(noinline) void GetVectorRange(void* outBegin, void* outEnd) {
        *(void* volatile*)outBegin = *(void* volatile*)outEnd;
    }
};
}

namespace ECBase {
template <class T>
class ECDynArray : public Core::Base {
public:
    void Clear(bool freeStorage);
};
}

class SceneTask {
public:
    virtual void Release(int freeMode);
};

class CRoom {
public:
    virtual ~CRoom() {}
    void DeleteObjectTasks();
    int pad0[0x2E0 / 4];                       // +0x04 .. +0x2E3 (vftable pointer at +0 is implicit)
    ECBase::ECDynArray<unsigned int> objects;  // +0x2E4
};

struct Holder { SceneTask* p; };
static __forceinline SceneTask* Get(int* e) { return ((Holder volatile*)e)->p; }

// FUNCTION: 0x005D2B20
void CRoom::DeleteObjectTasks()
{
    int* b;
    int* e;
    objects.GetVectorRange(&b, &e);
    int* it = *(int* volatile*)&b;
    int* last = *(int* volatile*)&e;
    if (it < last) {
        do {
            if (*it != 0) {
                if (SceneTask* t = Get(it))
                    t->Release(1);
            }
            ++it;
        } while (it < last);
    }
    objects.Clear(false);
}
