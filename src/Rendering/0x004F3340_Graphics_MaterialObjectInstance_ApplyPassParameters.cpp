namespace Graphics {
class MaterialParameterBlock;
class ParameterRequest;
class MaterialObject {
public:
    void ProvideParameter(ParameterRequest*, MaterialParameterBlock*);
};
}
class ResourceHandle {
public:
    Graphics::MaterialObject* Get();
    int unk0, unk4;
};
class Core {
public:
    template<class T> __declspec(noalias) void GetVectorRange(T* begin, T* end);
};
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default;
    unsigned size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst); }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + i);
    }
    T& AtOrDefault(unsigned i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
};
}
namespace Graphics {
class MaterialPass {
public:
    int pad0[0x98/4];
    Core requests;
};
class MaterialObjectInstance {
public:
    int unk0;
    ResourceHandle res;
    int unkC;
    bool flag10;
    char pad11[0x1b];
    std::vector<MaterialParameterBlock*> passBlocks;
    bool ProvideParameter(ParameterRequest*, void*);
    void ApplyPassParameters(MaterialPass* pass, unsigned index);
};
}
// FUNCTION: 0x004F3340
void Graphics::MaterialObjectInstance::ApplyPassParameters(MaterialPass* pass, unsigned index)
{
    if (flag10) {
        MaterialParameterBlock* block = passBlocks.AtOrDefault(index);
        pass->requests.GetVectorRange<void*>((void**)&pass, (void**)&index);
        ParameterRequest**& cur = (ParameterRequest**&)pass;
        while (cur < (ParameterRequest**)index) {
            ParameterRequest* request = *cur;
            if (!ProvideParameter(request, block))
                res.Get()->ProvideParameter(request, block);
            ++cur;
        }
    }
}


