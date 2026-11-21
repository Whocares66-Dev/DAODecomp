extern "C" void __cdecl _invalid_parameter_noinfo();
void __cdecl operator delete(void*) throw();
extern unsigned int DAT_00c39a58;
struct NxVec3;
namespace Physics { class ActorUserRecord; }

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<> class vector<NxVec3> {
public:
    ~vector();
    int pad[4];
};
template<> class vector<Physics::ActorUserRecord> {
public:
    ~vector();
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline unsigned int Size() const { return this->first == 0 ? 0 : (unsigned int)(this->last - this->first); }
    T* Data() const { return this->first; }
    __forceinline T& At(const unsigned int& i) {
        T* p;
        if (this->first != 0 && i < Size()) {
            // The underlying vector subscript performs its own range check.
            if (!(i < Size()))
                _invalid_parameter_noinfo();
            p = &this->first[i];
        } else {
            p = (T*)&DAT_00c39a58;
        }
        return *p;
    }
    __forceinline T& Back() { return At(Size() - 1); }
    void RemoveAt(unsigned int index) throw();
};
}

class PhysicsScene;

class NXU_userNotify {
public:
    virtual ~NXU_userNotify() {}
};

namespace Physics {
class UserDataEncoder : public NXU_userNotify {
public:
    int unk4;
    int unk8;
    std::vector<ActorUserRecord> actors;
    std::vector<NxVec3> shapes;
    ECBase::ECDynArray<unsigned int> indices;
    int unk3C;
    int unk40;
    PhysicsScene* scene44;
    virtual ~UserDataEncoder();
};
}

// FUNCTION: 0x00826740
Physics::UserDataEncoder::~UserDataEncoder()
{
    while (indices.Size() != 0) {
        unsigned int idx = indices.Size() - 1;
        operator delete((void*)indices.At(idx));
        indices.RemoveAt(indices.Size() - 1);
    }
    if (unk3C != 0) {
        operator delete((void*)unk3C);
        unk3C = 0;
    }
}
