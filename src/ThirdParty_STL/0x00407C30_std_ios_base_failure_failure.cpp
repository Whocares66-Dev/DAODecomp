namespace std {
class exception {
public:
    virtual ~exception();
    virtual void vf04();
};
class runtime_error : public exception {
public:
    runtime_error(const exception&);
    virtual ~runtime_error();
    virtual void vf04();
};
namespace ios_base {
class failure : public runtime_error {
public:
    failure(const exception&);
};
}
}

// FUNCTION: 0x00407C30
std::ios_base::failure::failure(const std::exception& e) : std::runtime_error(e) {
}
