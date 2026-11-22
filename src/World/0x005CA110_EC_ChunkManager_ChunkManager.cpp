#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "IAreaLayout.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace std {
template<class T> struct vector;
template<> struct vector<void*> {
    void* first;
    void* last;
    void* end;
    void* unk0C;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}


namespace EC {
class ChunkManager : public IAreaLayout {
public:

    char pad1[0x4B0 - 0x4A8];
    Multithreading::Mutex mutex4B0;
    std::vector<void*> field4D0;
    char pad2[0x4E8 - 0x4E0];
    std::vector<void*> viewers4E8;
    std::vector<void*> field4F8;
    char pad3[0x510 - 0x508];
    bool flag510;
    virtual ~ChunkManager();
    virtual void* GetLayoutChunk();
    void Unload();
};
}

// FUNCTION: 0x005CA110
EC::ChunkManager::~ChunkManager()
{
    bool loaded = flag510;
    if (loaded) {
        Unload();
    }
}
