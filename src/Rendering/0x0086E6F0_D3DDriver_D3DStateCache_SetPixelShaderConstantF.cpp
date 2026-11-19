struct IDirect3DDevice9 {
    virtual void vt0(); virtual void vt1(); virtual void vt2(); virtual void vt3(); virtual void vt4();
    virtual void vt5(); virtual void vt6(); virtual void vt7(); virtual void vt8(); virtual void vt9();
    virtual void vt10(); virtual void vt11(); virtual void vt12(); virtual void vt13(); virtual void vt14();
    virtual void vt15(); virtual void vt16(); virtual void vt17(); virtual void vt18(); virtual void vt19();
    virtual void vt20(); virtual void vt21(); virtual void vt22(); virtual void vt23(); virtual void vt24();
    virtual void vt25(); virtual void vt26(); virtual void vt27(); virtual void vt28(); virtual void vt29();
    virtual void vt30(); virtual void vt31(); virtual void vt32(); virtual void vt33(); virtual void vt34();
    virtual void vt35(); virtual void vt36(); virtual void vt37(); virtual void vt38(); virtual void vt39();
    virtual void vt40(); virtual void vt41(); virtual void vt42(); virtual void vt43(); virtual void vt44();
    virtual void vt45(); virtual void vt46(); virtual void vt47(); virtual void vt48(); virtual void vt49();
    virtual void vt50(); virtual void vt51(); virtual void vt52(); virtual void vt53(); virtual void vt54();
    virtual void vt55(); virtual void vt56(); virtual void vt57(); virtual void vt58(); virtual void vt59();
    virtual void vt60(); virtual void vt61(); virtual void vt62(); virtual void vt63(); virtual void vt64();
    virtual void vt65(); virtual void vt66(); virtual void vt67(); virtual void vt68(); virtual void vt69();
    virtual void vt70(); virtual void vt71(); virtual void vt72(); virtual void vt73(); virtual void vt74();
    virtual void vt75(); virtual void vt76(); virtual void vt77(); virtual void vt78(); virtual void vt79();
    virtual void vt80(); virtual void vt81(); virtual void vt82(); virtual void vt83(); virtual void vt84();
    virtual void vt85(); virtual void vt86(); virtual void vt87(); virtual void vt88(); virtual void vt89();
    virtual void vt90(); virtual void vt91(); virtual void vt92(); virtual void vt93(); virtual void vt94();
    virtual void vt95(); virtual void vt96(); virtual void vt97(); virtual void vt98(); virtual void vt99();
    virtual void vt100(); virtual void vt101(); virtual void vt102(); virtual void vt103(); virtual void vt104();
    virtual void vt105(); virtual void vt106(); virtual void vt107(); virtual void vt108();
    virtual long __stdcall SetPixelShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount);
};

namespace D3DDriver {
class D3DStateCache {
public:
    IDirect3DDevice9* device;  // +0
    void SetPixelShaderConstantF(unsigned int start_register, const void* data, unsigned int count, int unused);
};
}

// FUNCTION: 0x0086E6F0
void D3DDriver::D3DStateCache::SetPixelShaderConstantF(unsigned int start_register, const void* data, unsigned int count, int unused) {
    const float* d = (const float*)data;
    unsigned int c = count;
    IDirect3DDevice9* dev = device;
    dev->SetPixelShaderConstantF(start_register, d, c);
}
