#pragma once

namespace std {
struct wstring {
    char storage[28];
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

