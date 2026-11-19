namespace std {
template <class T>
struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    __forceinline int size() const { return _Myfirst == 0 ? 0 : (int)(_Mylast - _Myfirst); }
    __forceinline bool empty() const { return size() == 0; }
    __forceinline T* end() { return _Mylast; }
    __forceinline void pop_back() {
        T* f = _Myfirst;
        if (f != 0) {
            T* e = _Mylast;
            if (!empty()) _Mylast = e - 1;
        }
    }
};
}

namespace GraphicsStructures {
class XMLToGff4Converter {
public:
    void PopNodeType();
    int pad0[0x31];
    std::vector<int> nodeStack;
};
}

// FUNCTION: 0x00599F00
void GraphicsStructures::XMLToGff4Converter::PopNodeType()
{
    nodeStack.pop_back();
}
