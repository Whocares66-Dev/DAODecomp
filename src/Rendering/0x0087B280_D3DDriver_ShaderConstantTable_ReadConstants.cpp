// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include <d3dx9shader.h>
#include <string.h>

void operator delete(void *p) throw();
void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class T> struct less
{
    char unused;
};
class string
{
  public:
    string()
    {
        res = 15;
        size = 0;
        buf[0] = 0;
    }
    ~string()
    {
        if (res >= 16)
            operator delete(*(void **)buf);
    }
    void *assign(const char *p, unsigned int count);
    int unk00;
    char buf[16];
    unsigned int size;
    unsigned int res;
};
template <class T> class vector
{
  public:
    void push_back(const T &v);
    void *proxy;
    T *first;
    T *last;
    T *end;
};
template <class It, class D, class P> void _Sort(It first, It last, D count, P pred);
} // namespace std

namespace D3DDriver
{
struct ShaderConstant
{

    std::string name;
    unsigned int kind;
    unsigned int registerIndex;
    unsigned int registerCount;
    bool colMajor;
};

namespace ShaderConstantTable
{
void __cdecl ReadConstants(ID3DXConstantTable *table, std::vector<ShaderConstant> *out);
}
} // namespace D3DDriver

// FUNCTION: 0x0087B280
void __cdecl D3DDriver::ShaderConstantTable::ReadConstants(ID3DXConstantTable *table, std::vector<ShaderConstant> *out)
{
    static const unsigned int s_registerSetKind[3] = {2, 1, 0};
    union {
        unsigned int count;
        std::less<ShaderConstant> pred;
    } work;
    unsigned int i;
    D3DXCONSTANTTABLE_DESC tdesc;
    D3DXCONSTANT_DESC desc;
    table->GetDesc(&tdesc);
    i = 0;
    if (i < tdesc.Constants)
        do
        {
            D3DXHANDLE h = table->GetConstant(0, i);
            work.count = 1;
            table->GetConstantDesc(h, &desc, &work.count);
            if (desc.RegisterSet != D3DXRS_SAMPLER)
            {
                ShaderConstant c;
                c.registerIndex = desc.RegisterIndex;
                c.registerCount = desc.RegisterCount;
                c.name.assign(desc.Name, strlen(desc.Name));
                c.colMajor = desc.Class == D3DXPC_MATRIX_COLUMNS;
                c.kind = s_registerSetKind[desc.RegisterSet];
                out->push_back(c);
            }
        } while (++i < tdesc.Constants);
    work.pred.unused = 0;
    ShaderConstant *last = out->last;
    if (out->first > last)
        _invalid_parameter_noinfo();
    ShaderConstant *first = out->first;
    if (first > out->last)
        _invalid_parameter_noinfo();
    std::_Sort(first, last, last - first, work.pred);
}
