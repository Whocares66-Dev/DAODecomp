void operator_delete(void* p);

namespace std {
template<class T>
struct vector {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* operator=(const void* other);
    int pad[3];
};
}

namespace D3DDriver {
class ShaderMember;

class ShaderParameter {
public:
    ShaderParameter(const ShaderParameter& source);
    void FUN_004C1670(const void* src, int a, int b);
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

// FUNCTION: 0x00872DD0
D3DDriver::ShaderParameter::ShaderParameter(const ShaderParameter& source)
    : v2c(0), v3c(0)
{
    FUN_004C1670(&source, 0, -1);
    kind = source.kind;
    registerIndex = source.registerIndex;
    registerCount = source.registerCount;
    unk28 = source.unk28;
    v2c = (const void*)&source.v2c;
    v3c = (const void*)&source.v3c;
}
