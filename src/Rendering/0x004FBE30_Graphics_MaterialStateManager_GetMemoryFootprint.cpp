#include <intrin.h>
namespace Graphics {
struct MaterialState;
}

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    int raw;
    int unk4;
    ~SynchSafePointer();
    void MakeWeak();
    void Release();
};
}

namespace std {
template <class T>
struct vector {
    int* first;
    int* last;
    int* end;
    static int s_default;
    unsigned size() {
        return first == 0 ? 0 : (unsigned)(((char*)last - (char*)first) >> 3);
    }
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialStateManager : public IMemoryFootprint {
public:
    virtual void PurgeExpired();
    virtual ~MaterialStateManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk4;
    std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState>> IMemoryFootprint_data;
};
}

class Stub {
public:
Graphics::IMemoryFootprint* GetDword_0x0();
};

extern int DAT_00C31024;
extern int DAT_00C31040;

// FUNCTION: 0x004FBE30
void Graphics::MaterialStateManager::GetMemoryFootprint(int* main, int* other)
{
    *main = 0;
    *other = 0;
    *main = *main + 0x5f4;
    *main = *main + DAT_00C31024 * 2;
    *main = *main + DAT_00C31040 * 2;
    unsigned count = (IMemoryFootprint_data.first == 0)
        ? 0
        : (unsigned)(((char*)IMemoryFootprint_data.last - (char*)IMemoryFootprint_data.first) >> 3);
    for (unsigned i = 0; i < count; ++i) {
        int* p;
        int* first = IMemoryFootprint_data.first;
        if (i < (first ? (unsigned)(((char*)IMemoryFootprint_data.last - (char*)first) >> 3) : 0)) {
            _ReadWriteBarrier();
            p = first + i * 2;
        } else {
            p = &std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState>>::s_default;
        }
        if (*p != 0) {
            Graphics::IMemoryFootprint* f = ((Stub*)p)->GetDword_0x0();
            int x;
            int y;
            f->GetMemoryFootprint(&y, &x);
            *main = *main + y;
            *other = *other + x;
        }
    }
}



