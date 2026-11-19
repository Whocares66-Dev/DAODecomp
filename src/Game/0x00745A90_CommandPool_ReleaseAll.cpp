struct Command;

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

class CommandPool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<Command*> records;
    unsigned int usedCount;
    void Release(void* command);
    void ReleaseAll();
};

// FUNCTION: 0x00745A90
void CommandPool::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0) {
        do {
            Command** ref;
            if (i < records.size()) {
                ref = records.first + i;
            } else {
                ref = &ECBase::ECDynArray<Command*>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}
