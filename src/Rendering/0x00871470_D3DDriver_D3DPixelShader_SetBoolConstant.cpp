namespace D3DDriver {

#define DAO_VF(n) virtual void vf##n();

class IDirect3DDevice9 {
public:
    DAO_VF(0) DAO_VF(1) DAO_VF(2) DAO_VF(3) DAO_VF(4) DAO_VF(5) DAO_VF(6) DAO_VF(7) DAO_VF(8) DAO_VF(9)
    DAO_VF(10) DAO_VF(11) DAO_VF(12) DAO_VF(13) DAO_VF(14) DAO_VF(15) DAO_VF(16) DAO_VF(17) DAO_VF(18) DAO_VF(19)
    DAO_VF(20) DAO_VF(21) DAO_VF(22) DAO_VF(23) DAO_VF(24) DAO_VF(25) DAO_VF(26) DAO_VF(27) DAO_VF(28) DAO_VF(29)
    DAO_VF(30) DAO_VF(31) DAO_VF(32) DAO_VF(33) DAO_VF(34) DAO_VF(35) DAO_VF(36) DAO_VF(37) DAO_VF(38) DAO_VF(39)
    DAO_VF(40) DAO_VF(41) DAO_VF(42) DAO_VF(43) DAO_VF(44) DAO_VF(45) DAO_VF(46) DAO_VF(47) DAO_VF(48) DAO_VF(49)
    DAO_VF(50) DAO_VF(51) DAO_VF(52) DAO_VF(53) DAO_VF(54) DAO_VF(55) DAO_VF(56) DAO_VF(57) DAO_VF(58) DAO_VF(59)
    DAO_VF(60) DAO_VF(61) DAO_VF(62) DAO_VF(63) DAO_VF(64) DAO_VF(65) DAO_VF(66) DAO_VF(67) DAO_VF(68) DAO_VF(69)
    DAO_VF(70) DAO_VF(71) DAO_VF(72) DAO_VF(73) DAO_VF(74) DAO_VF(75) DAO_VF(76) DAO_VF(77) DAO_VF(78) DAO_VF(79)
    DAO_VF(80) DAO_VF(81) DAO_VF(82) DAO_VF(83) DAO_VF(84) DAO_VF(85) DAO_VF(86) DAO_VF(87) DAO_VF(88) DAO_VF(89)
    DAO_VF(90) DAO_VF(91) DAO_VF(92) DAO_VF(93) DAO_VF(94) DAO_VF(95) DAO_VF(96) DAO_VF(97) DAO_VF(98) DAO_VF(99)
    DAO_VF(100) DAO_VF(101) DAO_VF(102) DAO_VF(103) DAO_VF(104) DAO_VF(105) DAO_VF(106) DAO_VF(107) DAO_VF(108) DAO_VF(109)
    DAO_VF(110) DAO_VF(111) DAO_VF(112)
    virtual long __stdcall SetPixelShaderConstantB(unsigned int startRegister, const void* data, unsigned int count);
};

class ShaderParameter {
public:
    int pad0[7];
    int unk1C;                    // +0x1c (3 = bool constant)
    unsigned int startRegister;   // +0x20
};

class D3DPixelShader {
public:
    void SetBoolConstant(ShaderParameter* param, const void* data, unsigned int size);
    int pad0[9];
    IDirect3DDevice9** deviceRef; // +0x24
};

}

// FUNCTION: 0x00871470
void D3DDriver::D3DPixelShader::SetBoolConstant(ShaderParameter* param, const void* data, unsigned int size)
{
    if (param != 0 && param->unk1C == 3) {
        (*deviceRef)->SetPixelShaderConstantB(param->startRegister, data, size >> 2);
    }
}
