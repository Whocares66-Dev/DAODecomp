namespace D3DDriver {
class ShaderConstantTable {
public:
    static unsigned int __stdcall GetRegisterCount(int a1, unsigned int a2, int a3, unsigned int a4);
};
}

// FUNCTION: 0x0087A080
unsigned int __stdcall D3DDriver::ShaderConstantTable::GetRegisterCount(int a1, unsigned int a2, int a3, unsigned int a4)
{
    if (a2 <= 4) {
        return a1 * a3;
    }
    return a4 >> 4;
}
