#include <map>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
template<> struct vector<void*> {
    int pad[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace Multithreading {

}

namespace TexManager {
struct TextureShape {
    int a;
    bool operator<(const TextureShape& o) const { return a < o.a; }
};
struct PoolEntry;

typedef std::map<TextureShape, std::vector<PoolEntry*> > ShapeMapBase;
struct ShapeMap : public ShapeMapBase {
    __forceinline void Free() { _Tidy(); }
};

struct ShapeTable {
    int mapraw[3];
    int pad[5];
    int vecraw[4];
    __forceinline ~ShapeTable() {
        ((std::vector<PoolEntry*>*)vecraw)->_Tidy();
        ((ShapeMap*)mapraw)->Free();
    }
};

class TexturePool {
public:
    ~TexturePool();
    void DestroyAll();

    std::vector<void*> specs;
    int unk10;
    ShapeTable shapes;
    Multithreading::Mutex mutex;
    int unk64;
    int pooledBytes;
    int freeCount;
};
}

// FUNCTION: 0x00849780
TexManager::TexturePool::~TexturePool()
{
    DestroyAll();
}
