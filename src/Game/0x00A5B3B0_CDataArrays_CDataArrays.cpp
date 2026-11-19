namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector();
    int pad[4];
};
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace GraphicsStructures {
class Array {
public:
    ~Array();
    int pad[4];
};
}

namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ~ECDynArray();
    int pad[4];
};
}

namespace ECMemory {
void __cdecl Free(void* p);
}

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    std::vector<void*>* integers;
    std::vector<void*>* floats;
    std::vector<void*>* flags;
    std::vector<void*>* objects;
    std::vector<std::wstring>* strings;
    GraphicsStructures::Array* vectors;
    ECBase::ECDynArray<Math::Vector4f>* quaternions;
};

// FUNCTION: 0x00A5B3B0
CDataArrays::~CDataArrays()
{
    std::vector<void*>* p = integers;
    if (p != 0) {
        p->_Tidy();
        ECMemory::Free(p);
        integers = 0;
    }
    p = floats;
    if (p != 0) {
        p->_Tidy();
        ECMemory::Free(p);
        floats = 0;
    }
    p = flags;
    if (p != 0) {
        p->_Tidy();
        ECMemory::Free(p);
        flags = 0;
    }
    p = objects;
    if (p != 0) {
        p->_Tidy();
        ECMemory::Free(p);
        objects = 0;
    }
    std::vector<std::wstring>* s = strings;
    if (s != 0) {
        s->~vector();
        ECMemory::Free(s);
        strings = 0;
    }
    GraphicsStructures::Array* a = vectors;
    if (a != 0) {
        a->~Array();
        ECMemory::Free(a);
        vectors = 0;
    }
    ECBase::ECDynArray<Math::Vector4f>* q = quaternions;
    if (q != 0) {
        q->~ECDynArray();
        ECMemory::Free(q);
        quaternions = 0;
    }
}
