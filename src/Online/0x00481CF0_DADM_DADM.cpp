// Candidate for 0x00481CF0 DADM::~DADM. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    ~wstring() throw();
    int unk[5];
};

template<class T>
class vector {
public:
    void _Tidy() throw();
    int unk[4];
};

template<class T>
class deque {
public:
    ~deque() throw();
    int unk[9];
};
}

class DADM : public std::wstring {
public:
    ~DADM() throw();
    int pad0[(0x168 - 0x14) / 4];
    std::deque<unsigned int> queue;  // +0x168
    std::vector<void*> listA; // +0x18c
    std::vector<void*> listB; // +0x19c
    std::vector<void*> listC; // +0x1ac
};

// FUNCTION: 0x00481CF0
DADM::~DADM() throw()
{
    listC._Tidy();
    listB._Tidy();
    listA._Tidy();
}
