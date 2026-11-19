namespace ECMemory {
void __cdecl operator_delete(void *p);
}

namespace Core {
class PointerArray {
public:
    void *data;
    int count;
    void Free();
};
}

// FUNCTION: 0x005C8650
void Core::PointerArray::Free()
{
    ECMemory::operator_delete(data);
    data = 0;
    count = 0;
}
