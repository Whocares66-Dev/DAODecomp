// Candidate for 0x004F4250 Graphics::MaterialObjectInstance::PreparePassBlock

struct Math_Vector4f { float v[4]; };

extern "C" void __cdecl _invalid_parameter_noinfo(void);
void* operator_new(unsigned int size);

namespace Graphics {
    class MaterialParameterBlock;
    class MaterialPass;
}

namespace std {
    template<class T> class vector {
    public:
        int _Alval;
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
        static T s_default;
        vector(unsigned int count);
        void insert(void* outIter, void* where, T* wherePtr, T* value);
        unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
        unsigned int capacity() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Myend - _Myfirst); }
        T& operator[](unsigned int i)
        {
            if (!(i < size()))
                _invalid_parameter_noinfo();
            return *(_Myfirst + i);
        }
        T& AtOrDefault(unsigned int i)
        {
            if (i < size())
                return (*this)[i];
            return s_default;
        }
        __forceinline void push_back(T v)
        {
            if (size() < capacity()) {
                T* p = _Mylast;
                *p = v;
                _Mylast = p + 1;
            } else {
                T* last = _Mylast;
                if (_Myfirst > last)
                    _invalid_parameter_noinfo();
                struct { const void* c; T* p; } outIter;
                insert(&outIter, this, last, (T*)&v);
            }
        }
    };
}

namespace Graphics {
    class MaterialParameterBlock {
    public:
        std::vector<Math_Vector4f> vec;
        int unk10;
        void* pass14;
        MaterialParameterBlock() : vec(0) {
            unk10 = -1;
            pass14 = 0;
        }
        void Allocate(unsigned int registers);
    };

    class MaterialPass {
    public:
        char pad0[0xf0];
        unsigned int registers;
        void InitParameterBlock(MaterialParameterBlock* pb);
    };

    class MaterialObjectInstance {
    public:
        char pad0[0x2c];
        std::vector<MaterialParameterBlock*> passBlocks;
        void PreparePassBlock(MaterialPass* pass, unsigned int index);
    };
}

// FUNCTION: 0x004F4250
void Graphics::MaterialObjectInstance::PreparePassBlock(MaterialPass* pass, unsigned int index)
{
    while (!(index < passBlocks.size())) {
        passBlocks.push_back(new MaterialParameterBlock());
    }
    MaterialParameterBlock* pb = passBlocks.AtOrDefault(index);
    if (pb->pass14 != pass)
        pass->InitParameterBlock(pb);
    else
        pb->Allocate(pass->registers);
}
