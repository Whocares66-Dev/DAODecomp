// Candidate for 0x006EB1D0 SmartData::IAttribute::NotifyObservers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Stub {
class TailCallVirtual {
public:
    void TailCallVirtual_0xC(void* owner);
};
}

namespace SmartData {
class IAttribute {
public:
    void NotifyObservers();
    int unk0;
    Stub::TailCallVirtual IAttribute_data;
};
}

// FUNCTION: 0x006EB1D0
void SmartData::IAttribute::NotifyObservers()
{
    IAttribute_data.TailCallVirtual_0xC(this);
}
