#pragma once

namespace General {
class TokenInner {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void* Resolve(unsigned int key);
};
}

namespace General {
class Token {
public:
    virtual ~Token();  // slot 0, 0x005545D0
    unsigned int GetValue(unsigned int key);
    TokenInner inner;  // at +4
};
}


