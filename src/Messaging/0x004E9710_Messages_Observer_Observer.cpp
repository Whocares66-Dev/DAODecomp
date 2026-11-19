// Candidate for 0x004E9710 Messages::Observer::Observer. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Messages { class Observable; }

namespace std {
template<class T>
struct vector {
    explicit vector(unsigned int count);
    ~vector();
};
}

namespace Messages {
class Observer {
public:
    Observer();
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
private:
    std::vector<Observable*> observed;
};
}

// FUNCTION: 0x004E9710
Messages::Observer::Observer() : observed(0)
{
}
