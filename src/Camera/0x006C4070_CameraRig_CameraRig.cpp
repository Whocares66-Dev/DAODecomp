// Candidate for 0x006C4070 CameraRig::~CameraRig. Check: python tools/daocheck.py <this file>

void operator delete(void* p);

class CameraRigShake;

namespace std {
template<class T>
class vector {
public:
    void _Tidy() throw();
    int pad[4];
    ~vector() { _Tidy(); }
};
}

class NearFadeTree {
public:
    char pad0[4];
    void* head;
    int size;
    char pad1[8];
    void* erase(void* retIter, void* firstCont, void* firstNode, void* lastCont, void* lastNode);
    ~NearFadeTree() {
        void* self[2];
        void* last = head;
        void* first = *(void* volatile*)last;
        erase(self, this, first, this, last);
        operator delete(head);
        head = 0;
        size = 0;
    }
};

template<int N>
class ChunkPool {
public:
    char pad0[0x44];
    ~ChunkPool();
};

class CameraRig {
public:
    char pad0[0xA8];
    NearFadeTree nearFadeTargets;
    ChunkPool<160> behaviourPool;
    std::vector<void*> behaviours;
    void* cutscenePlayer;
    CameraRigShake* shake;
    ~CameraRig();
    void ReleaseAllBehaviours();
};

// FUNCTION: 0x006C4070
CameraRig::~CameraRig()
{
    if (shake != 0) {
        operator delete(shake);
    }
    shake = 0;
    ReleaseAllBehaviours();
}
