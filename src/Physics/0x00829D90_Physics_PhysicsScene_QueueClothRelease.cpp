namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int unk0;
    int unk4;
};
}

namespace std {
template <class T>
struct vector {
    void push_back(const T& value);
};
}

namespace Physics {
class PhysicsScene {
public:
    virtual ~PhysicsScene();
    int field4;
    char pad1[0x124 - 0x8];
    std::vector<unsigned int> clothQueue;   // +0x124
    void QueueClothRelease(unsigned int cloth);
};
}

// FUNCTION: 0x00829D90
namespace Physics {
void PhysicsScene::QueueClothRelease(unsigned int cloth)
{
    Multithreading::ScopedLock lock(&this->field4, false);
    lock.Lock(-1);
    this->clothQueue.push_back(cloth);
}
}
