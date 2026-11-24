namespace ECMemory {
}

namespace Core {
class PointerArray {
public:
    void *data;
    int count;
    void DeleteAllRaw();
};
}

// FUNCTION: 0x007CAD90
void Core::PointerArray::DeleteAllRaw()
{
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        ::operator delete(((void**)data)[i]);
        ((void**)data)[i] = 0;
    }
}
