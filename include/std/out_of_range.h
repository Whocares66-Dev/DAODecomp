#pragma once

namespace std {
class exception {
public:
    virtual ~exception();
    virtual void vf04();
};
}

namespace std {
class logic_error : public exception {
public:
    logic_error(const char* message);
    virtual ~logic_error();
    virtual void vf04();
};
}

namespace std {
class out_of_range : public std::logic_error {
public:
    out_of_range(const char* message);
};
}
