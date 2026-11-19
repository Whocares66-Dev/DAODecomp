// Candidate for 0x00871CA0 D3DDriver::ShaderParameter::~D3DDriver::ShaderParameter.

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    T* first;
    T* last;
    T* end;
};
}

void operator_delete(void* p);

namespace D3DDriver {
class ShaderParameter {
public:
    ~ShaderParameter();
    int unk0;
    void* buf4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned unk18;
    int pad1C[4];
    std::vector<void*> v2c;
    int pad38;
    std::vector<void*> v3c;
};
}

// FUNCTION: 0x00871CA0
D3DDriver::ShaderParameter::~ShaderParameter()
{
    v3c._Tidy();
    v2c._Tidy();
    if (unk18 >= 0x10) {
        operator_delete(buf4);
    }
    unk18 = 0xf;
    unk14 = 0;
    *(unsigned char*)&buf4 = 0;
}
