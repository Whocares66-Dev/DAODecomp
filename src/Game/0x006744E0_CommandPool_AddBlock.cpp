struct Command {
    int unk0[5];
};

void* operator_new(unsigned int size);
extern "C" void _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;

    void push_back(const T& value);
    void resize(unsigned int size);
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;

    __forceinline int size() const {
        return first == 0 ? 0 : (reinterpret_cast<int>(last) - reinterpret_cast<int>(first)) >> 2;
    }

    __forceinline T* GetAt(unsigned int index) {
        if (index < static_cast<unsigned int>(size())) {
            if (!(index < static_cast<unsigned int>(size()))) {
                _invalid_parameter_noinfo();
            }
            return reinterpret_cast<T*>(reinterpret_cast<unsigned int>(first) + index * sizeof(T));
        }
        return &s_default;
    }
};
}

struct CommandPool {
    std::vector<void*> blocks;
    ECBase::ECDynArray<Command*> records;
    unsigned int usedCount;

    bool AddBlock(unsigned int count);
};

// FUNCTION: 0x006744E0
bool CommandPool::AddBlock(unsigned int count)
{
    unsigned int n = count;
    if (n <= 1) {
        n = 1;
    }
    Command* block = static_cast<Command*>(operator_new(n * sizeof(Command)));
    if (block == 0) {
        return false;
    }
    blocks.push_back(static_cast<void*>(block));
    ECBase::ECDynArray<Command*>* list = &records;
    int used = list->size();
    list->resize(used + n);
    for (unsigned int i = 0; i < n; ++i) {
        *list->GetAt(used + i) = block + i;
    }
    return true;
}
