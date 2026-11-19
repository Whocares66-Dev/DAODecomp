// Candidate for 0x0064C3C0 GroupHostility::~GroupHostility.

namespace std {
template <class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECMemory {
void operator_delete(void* p);
}

class GroupHostility {
public:
    std::vector<void*>* hostility;
    void ClearHostility();
    ~GroupHostility();
};

// FUNCTION: 0x0064C3C0
GroupHostility::~GroupHostility()
{
    ClearHostility();
    std::vector<void*>* v = hostility;
    if (v != 0) {
        v->_Tidy();
        ECMemory::operator_delete(v);
        hostility = 0;
    }
}
