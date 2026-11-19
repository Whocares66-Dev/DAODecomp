namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    __forceinline ~vector() throw() { _Tidy(); }
};
}

namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void StopObservingAll();
private:
    std::vector<void*> observed;
};
}

// FUNCTION: 0x004E9860
Messages::Observer::~Observer()
{
    StopObservingAll();
}
