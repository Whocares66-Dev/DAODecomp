namespace SmartData {
class TokenManager {
public:
    void* GetObject(unsigned int key);
};
}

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

class Token {
public:
    virtual ~Token();
    TokenInner inner;  // at +4
    unsigned int GetValue(unsigned int key);
};
}

// FUNCTION: 0x00650F70
unsigned int General::Token::GetValue(unsigned int key)
{
    void* pvVar1 = inner.Resolve(key);
    SmartData::TokenManager* mgr = (SmartData::TokenManager*)this;
    pvVar1 = mgr->GetObject((unsigned int)pvVar1);
    return (unsigned int)pvVar1;
}
