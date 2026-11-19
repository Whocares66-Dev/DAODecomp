namespace std {
template<class T> struct vector {
    bool empty();
};
}

namespace Core {
template<class T> class VectorBase {
public:
    void VectorClear(char clear);
};
}

extern void* DAT_00C31144;

// The game's ECBase::ECDynArray layout (see src/Core/0x005D6390_ECBase_ECDynArray_At.cpp):
// pad0, first, last; size() = first ? last - first : 0; At(i) = i < size() ? &first[i] : &s_default.
struct ECDynArrayStandIn {
    int pad0;
    void** first;
    void** last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void** AtOrDefault(unsigned int i) {
        if (i < size()) return first + i;
        return (void**)&DAT_00C31144;
    }
};

namespace Graphics {
class MaterialPass {
public:
    static int s_parameterPoolUsed;
    static std::vector<void*> s_parameterPoolFullBlocks;
    static void __cdecl ResetParameterPool();
};
}

// FUNCTION: 0x00505C90
void __cdecl Graphics::MaterialPass::ResetParameterPool()
{
    s_parameterPoolUsed = 0;
    if (!s_parameterPoolFullBlocks.empty()) {
        ECDynArrayStandIn* a = (ECDynArrayStandIn*)&s_parameterPoolFullBlocks;
        unsigned int n = a->size();
        for (unsigned int i = 0; i < n; ++i) {
            void** p = a->AtOrDefault(i);
            operator delete(*p);
        }
        ((Core::VectorBase<void*>*)&s_parameterPoolFullBlocks)->VectorClear(0);
    }
}
