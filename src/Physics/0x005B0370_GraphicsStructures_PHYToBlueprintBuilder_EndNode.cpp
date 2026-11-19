namespace std {
template<class T> struct vector {
    int proxy;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst); }
    void resize(unsigned int newSize);
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void EndNode();
private:
    char pad0[0xc];
    std::vector<int> data;
};
}

// FUNCTION: 0x005B0370
void GraphicsStructures::PHYToBlueprintBuilder::EndNode()
{
    data.resize(data.size() - 1);
}
