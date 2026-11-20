namespace std {
class exception {
public:
    virtual ~exception();
    virtual void vf04();
};
class logic_error : public exception {
public:
    logic_error(const char* message);
    virtual ~logic_error();
    virtual void vf04();
};
class out_of_range : public logic_error {
public:
    out_of_range(const char* message);
};
}

// FUNCTION: 0x004075D0
std::out_of_range::out_of_range(const char* message) : logic_error(message) {}
