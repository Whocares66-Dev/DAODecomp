struct D3DVERTEXELEMENT9;
struct IDirect3DVertexDeclaration9;
void* operator_new(unsigned int size);
class IDirect3DDevice9 {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
    virtual void f60();
    virtual void f61();
    virtual void f62();
    virtual void f63();
    virtual void f64();
    virtual void f65();
    virtual void f66();
    virtual void f67();
    virtual void f68();
    virtual void f69();
    virtual void f70();
    virtual void f71();
    virtual void f72();
    virtual void f73();
    virtual void f74();
    virtual void f75();
    virtual void f76();
    virtual void f77();
    virtual void f78();
    virtual void f79();
    virtual void f80();
    virtual void f81();
    virtual void f82();
    virtual void f83();
    virtual void f84();
    virtual void f85();
    virtual long __stdcall CreateVertexDeclaration(const D3DVERTEXELEMENT9*, IDirect3DVertexDeclaration9**);
};
namespace D3DDriver {
struct Entry8 { unsigned char b[8]; };
struct CreateDeviceDeclarationElement { int stream; int offset; int type; int usage; unsigned char usageIndex; unsigned char pad[7]; };
class D3DVertexDeclaration {
public:
    struct CreateDeviceDeclaration { static const unsigned int s_elementTypeToD3D[18]; static const unsigned int s_elementUsageToD3D[14]; };

    int unk0[4];
    IDirect3DVertexDeclaration9* d3dDeclaration;
    void* elements;
    void CreateDeviceDeclaration(int*, IDirect3DDevice9*);
};
}
// FUNCTION: 0x00879DE0
void D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration(int* param_1, IDirect3DDevice9* device)
{
    CreateDeviceDeclarationElement* src = (CreateDeviceDeclarationElement*)param_1;
    CreateDeviceDeclarationElement* s = src;
    unsigned int count = 1;
    while (s->stream != -1) { ++s; ++count; }
    Entry8* arr = new Entry8[count];
    unsigned char* dst = (unsigned char*)arr;
    *(unsigned short*)(dst + count * 8 - 8) = 0xff;
    *(unsigned short*)(dst + count * 8 - 6) = 0;
    dst[count * 8 - 4] = 0x11; dst[count * 8 - 3] = 0; dst[count * 8 - 2] = 0; dst[count * 8 - 1] = 0;
    int n = (int)count - 1;
    if (n > 0) {
        unsigned char* d = dst + 4;
        CreateDeviceDeclarationElement* e = src;
        do {
            *(short*)(d - 4) = (short)e->stream; *(short*)(d - 2) = (short)e->offset;
            d[0] = (unsigned char)CreateDeviceDeclaration::s_elementTypeToD3D[e->type]; d[1] = 0;
            d[2] = (unsigned char)CreateDeviceDeclaration::s_elementUsageToD3D[e->usage]; d[3] = e->usageIndex;
            ++e; d += 8; --n;
        } while (n != 0);
    }
    IDirect3DVertexDeclaration9* decl;
    device->CreateVertexDeclaration((const D3DVERTEXELEMENT9*)dst, &decl);
    elements = dst; d3dDeclaration = decl;
}

