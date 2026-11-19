namespace std {
struct wstring {
    wstring();
    ~wstring();
};
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    int pad;
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace GraphicsStructures {
class StreamData {
public:
    int kind;
    int semantic;
    int elementType;
    int indexType;
    int count;
    int primitiveType;
    unsigned char instance;
    unsigned char looping;
    unsigned char pad1A[2];
    int frequency;
    std::vector<unsigned short> indices;
    std::vector<void*> vec30;
    std::vector<float> points;
    std::wstring name50;
    StreamData();
    ~StreamData();
};
}

// FUNCTION: 0x005B3FC0
GraphicsStructures::StreamData::StreamData()
    : kind(0), semantic(-1), elementType(-1), indexType(-1), count(0), primitiveType(0),
      instance(0), looping(0), frequency(1) {
}
