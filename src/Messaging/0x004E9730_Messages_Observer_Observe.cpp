namespace Core {
template<class T>
struct VectorOps {
    int VectorIndexOf(T* value);
    void push_back(T* value);
};
}

namespace Messages {
class Observer;

class Observable {
public:
    virtual void Slot0();
    virtual void Slot1(Observer* observer);
    virtual void RemoveObserver(Observer* observer);
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void Observe(void* observable);
private:
    Core::VectorOps<void*> observed;
};
}

// FUNCTION: 0x004E9730
void Messages::Observer::Observe(void* observable)
{
    if (observable != 0) {
        static_cast<Observable*>(observable)->Slot1(this);
        if (observed.VectorIndexOf(&observable) == -1) {
            observed.push_back(&observable);
        }
    }
}
