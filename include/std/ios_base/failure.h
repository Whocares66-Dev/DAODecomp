#pragma once

namespace std {
class exception {
public:
    virtual ~exception();
    virtual void vf04();
};
}

namespace std {
class runtime_error : public exception {
public:
    runtime_error(const exception&);
    virtual ~runtime_error();
    virtual void vf04();
};
}

namespace std {
namespace ios_base {
class failure : public std::runtime_error {
public:
    failure(const exception&);
};
}
}
