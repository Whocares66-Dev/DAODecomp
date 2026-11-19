// Candidate for 0x00698460 CCObject::ListPopFront<unsigned int>.

namespace std {
template<class T>
class list {
public:
    T* front();
    void pop_front();
};
}

class Stub {
public:
    unsigned int GetDword_0x8();
};

class CCObject {
public:
    unsigned int ListPopFront();
};

// FUNCTION: 0x00698460
unsigned int CCObject::ListPopFront()
{
    unsigned int result = 0xffffffff;
    unsigned int count = ((Stub*)this)->GetDword_0x8();
    if (count > 0) {
        result = *((std::list<unsigned int>*)this)->front();
        ((std::list<unsigned int>*)this)->pop_front();
    }
    return result;
}
