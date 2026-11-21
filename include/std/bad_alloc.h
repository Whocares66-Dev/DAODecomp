#pragma once

namespace std {
class exception {
public:
    virtual ~exception();
    virtual void vf04();
};
}

namespace std {
class bad_alloc : public std::exception {
public:
    virtual ~bad_alloc();  // slot 0, 0x00401070
};
}
