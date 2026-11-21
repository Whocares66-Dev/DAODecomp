struct MaterialRangeEntry {
    unsigned char vertexStage;
    unsigned char floatFlag;
    unsigned char pad2;
    unsigned char pad3;
    unsigned int slotOffset;
    unsigned int startRegister;
    unsigned int count;
};

extern MaterialRangeEntry DAT_00c31160;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* endOfStorage;
    __forceinline unsigned size() const { return first == 0 ? 0 : static_cast<unsigned>(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
template<class T>
__forceinline T& AtOrEmpty(std::vector<T>& v, unsigned i) {
    if (i < v.size()) return v[i];
    return DAT_00c31160;
}
namespace Graphics {
class GraphicsDriver {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b();
    virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1a(); virtual void vf1b();
    virtual void vf1c(); virtual void vf1d(); virtual void vf1e(); virtual void vf1f();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2a(); virtual void vf2b();
    virtual void vf2c(); virtual void vf2d(); virtual void vf2e(); virtual void vf2f();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3a(); virtual void vf3b();
    virtual void vf3c(); virtual void vf3d(); virtual void vf3e(); virtual void vf3f();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48();
    virtual void SetShaderConstants(unsigned int startRegister, void* data, unsigned int count, unsigned char vertexStage, unsigned char floatFlag);
};

class MaterialPass {
public:
    static int s_parameterPoolBlock;
};

class MaterialParameterBlock {
public:
    void UploadConstantRanges(GraphicsDriver* device);
private:
    std::vector<MaterialRangeEntry> ranges;
    int unk10;
};
}

// FUNCTION: 0x00504470
void Graphics::MaterialParameterBlock::UploadConstantRanges(GraphicsDriver* device)
{
    const unsigned int count = ranges.size();
    unsigned int i = 0;
    if (count > i) {
        do {
            MaterialRangeEntry* range = &AtOrEmpty(ranges, i);
            device->SetShaderConstants(
                range->startRegister,
                reinterpret_cast<void*>(range->slotOffset * 16 + unk10 + MaterialPass::s_parameterPoolBlock),
                range->count, range->vertexStage, range->floatFlag);
            i++;
        } while (i < count);
    }
}
