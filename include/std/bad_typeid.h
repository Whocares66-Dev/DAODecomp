#pragma once

namespace std {
class exception {
public:
    virtual ~exception();
    virtual const char* what() const;
};
}

namespace std {
class bad_typeid : public std::exception {
public:
    virtual ~bad_typeid();  // slot 0, 0x008E10A6
};
}

