// Candidate for 0x00599E90 GraphicsStructures::StreamData::~StreamData.

namespace std {
struct wstring {
    ~wstring();
};
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    int pad;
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
    std::vector<void*> vec20;
    std::vector<void*> vec30;
    std::vector<void*> vec40;
    std::wstring name50;
    ~StreamData();
};
}

// FUNCTION: 0x00599E90
GraphicsStructures::StreamData::~StreamData() {}
