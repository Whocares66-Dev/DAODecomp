namespace std {
class exception {
public:
    virtual ~exception();
    virtual void vf04();
};
class bad_alloc : public exception {
public:
    virtual ~bad_alloc();
};
bad_alloc::~bad_alloc() {}
}
// FUNCTION: 0x00401060 std::bad_alloc::~bad_alloc
