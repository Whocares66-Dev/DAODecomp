struct Stub {
    void TailCallVirtual_0xC(void* p);
};

class Inner {
public:
    virtual float vf00();
};

class Setter {
public:
    virtual void vf00(float v);
};

namespace SmartData {
class NoMemberLookup {};
class CustomStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    void* ptr0C;
    void* ptr10;
    void* Set(float value);
};
}

// FUNCTION: 0x00735A00
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Set(float value)
{
    float cur = ((Inner*)ptr0C)->vf00();
    if (cur != value)
    {
        ((Setter*)ptr10)->vf00(value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
