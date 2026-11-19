namespace Core {
struct Vector {
    template<class T> void VectorRemoveValue(T* value);
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    Core::Vector* observers;
    void RemoveObserver(void* observer);
};
}

// FUNCTION: 0x004C4F10
void Messages::Observable::RemoveObserver(void* observer)
{
    Core::Vector* v = this->observers;
    if (v != 0) {
        v->VectorRemoveValue<void*>(&observer);
    }
}
