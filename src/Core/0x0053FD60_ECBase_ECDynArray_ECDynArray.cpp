// Candidate for 0x0053FD60 ECBase::ECDynArray<?>::~ECDynArray.

namespace Stub {
void NoOp(void* p);
}

void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (__thiscall *dtor)(void *));
void operator_delete(void* p);

namespace ECBase {
class ECDynArray {
public:
    void* data;
    ~ECDynArray();
};
}

// FUNCTION: 0x0053FD60
ECBase::ECDynArray::~ECDynArray()
{
    char* p = (char*)data;
    if (p != 0) {
        __ehvec_dtor(p, 0x50, *(int*)(p - 0x10), (void (__thiscall *)(void*))Stub::NoOp);
        operator_delete(p - 0x10);
    }
}
