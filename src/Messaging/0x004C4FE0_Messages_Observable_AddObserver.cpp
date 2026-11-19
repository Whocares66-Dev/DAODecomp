namespace Core {
struct Vector {
    int pad[4];
    Vector(unsigned int count);
    template<class T> int VectorIndexOf(T* value);
    template<class T> void push_back(T* value);
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    Core::Vector* observers;
    void AddObserver(void* observer);
};
}

// FUNCTION: 0x004C4FE0
void Messages::Observable::AddObserver(void* observer)
{
    if (observer != 0) {
        if (this->observers == 0) {
            this->observers = new Core::Vector(0);
        }
        Core::Vector* v = this->observers;
        if (v->VectorIndexOf<void*>(&observer) == -1) {
            v->push_back<void*>(&observer);
        }
    }
}
