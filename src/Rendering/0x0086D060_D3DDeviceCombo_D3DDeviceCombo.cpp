// Candidate for 0x0086D060 D3DDeviceCombo::D3DDeviceCombo.

namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    int _p[4];
};
}

struct D3DDSMSConflict;

class D3DDeviceCombo {
public:
    D3DDeviceCombo();
    char pad0[0x14];
    std::vector<unsigned int> list14;
    std::vector<unsigned int> list24;
    std::vector<int> list34;
    std::vector<int> list44;
    std::vector<D3DDSMSConflict> list54;
};

// FUNCTION: 0x0086D060
D3DDeviceCombo::D3DDeviceCombo()
    : list14(0), list24(0), list34(0), list44(0), list54(0)
{
}
