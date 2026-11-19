namespace Core {
template<class T>
struct VectorOps {
    void VectorRemoveValue(T& value);
};
}

namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void ObservableDestroyed(void* observable);
private:
    Core::VectorOps<void*> observed;
};
}

// FUNCTION: 0x004E96E0
void Messages::Observer::ObservableDestroyed(void* observable)
{
    observed.VectorRemoveValue(observable);
    OnNotifierDestroyed(observable);
}
