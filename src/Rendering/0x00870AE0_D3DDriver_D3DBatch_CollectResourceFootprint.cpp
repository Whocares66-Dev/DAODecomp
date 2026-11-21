extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MemoryFootprintTally; }
class D3DDriver {
public:
    class D3DVertexStreamDriver {
    public:
        virtual void unk0(); virtual void unk1(); virtual void unk2();
        virtual void unk3(); virtual void unk4();
        virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
    };
    class D3DBatch;
};
namespace std {
    template<class T> class vector {
    public:
        int unk0;
        T* first;
        T* last;
        T* limit;
        static T s_default;
        unsigned size() const { if (!first) return 0; return (unsigned)(last - first); }
        __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
        const T& operator[](unsigned i) const {
            if (i < size()) {
                return const_cast<vector*>(this)->at(i);
            } else {
                return s_default;
            }
        }
    };
}
class D3DDriver::D3DBatch {
public:
    int pad0[0x20 / 4];
    std::vector<D3DVertexStreamDriver*> vertexStreams;
    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
// FUNCTION: 0x00870AE0
void D3DDriver::D3DBatch::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    for (unsigned i = 0; i < vertexStreams.size(); ++i)
        { D3DVertexStreamDriver* const& stream = vertexStreams[i]; stream->CollectResourceFootprint(tally); }
}

