void operator_delete(void* p);

namespace std {
template<class T>
struct vector {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[3];
};
}

namespace D3DDriver {
class ShaderMember;

class ShaderParameter {
public:
    ShaderParameter();
    int unk0;
    struct Str {
        Str() {
            cap = 0xf;
            size = 0;
            *(unsigned char*)&b0 = 0;
        }
        ~Str() {
            if (cap >= 0x10) {
                operator_delete((void*)b0);
            }
        }
        int b0;
        int b1;
        int b2;
        int b3;
        int size;
        unsigned cap;
    } str;
    int kind;
    unsigned registerIndex;
    unsigned registerCount;
    int unk28;
    std::vector<unsigned char> v2c;
    int pad38;
    std::vector<ShaderMember> v3c;
};
}

// FUNCTION: 0x00872D50
D3DDriver::ShaderParameter::ShaderParameter()
    : kind(0), registerIndex(0), registerCount(0), unk28(0), v2c(0), v3c(0)
{
}
