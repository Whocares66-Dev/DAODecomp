namespace Core {
template<class T>
struct VectorOps {
    void VectorRemoveValue(T& value);
};
}

namespace Messages {
class Observer;

class Observable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void RemoveObserver(Observer* observer);
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void StopObserving(void* observable);
private:
    Core::VectorOps<void*> observed;
};
}

// FUNCTION: 0x004E96B0
void Messages::Observer::StopObserving(void* observable)
{
    Observable* piVar1 = static_cast<Observable*>(observable);
    if (observable != 0) {
        observed.VectorRemoveValue(observable);
        piVar1->RemoveObserver(this);
    }
}
