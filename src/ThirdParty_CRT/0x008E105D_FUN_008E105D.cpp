// Candidate for 0x008E105D FUN_008E105D. Check: python tools/daocheck.py <this file>

namespace std {
class exception {
public:
    virtual ~exception();
};

class bad_typeid : public exception {
public:
    virtual ~bad_typeid();
};
}

// FUNCTION: 0x008E105D
std::bad_typeid::~bad_typeid()
{
}
