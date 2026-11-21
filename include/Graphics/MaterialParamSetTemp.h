#pragma once

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();

};
}

namespace std {
template<class T> struct vector;
}

namespace std {
template<class T> struct vector_iterator {
    vector<T>* container;
    T* ptr;
    inline T& operator*() const;
    inline vector_iterator& operator++();
    inline bool operator!=(const vector_iterator& o) const;
};
}

namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int proxy;
    T* first;
    T* last;
    T* capEnd;
    inline unsigned int size() const;
    inline unsigned int capacity() const;
    inline vector_iterator<T> begin();
    inline vector_iterator<T> end();
    vector_iterator<T> insert(vector_iterator<T> where, const T& v);
    inline void push_back(const T& v);
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(wchar_t**) = 0;
    virtual void vf0C();
    int pad0[1];
};
}

namespace Graphics {
class MaterialParamSetTemp : public Graphics::MaterialBuilderTemp {
public:
    virtual ~MaterialParamSetTemp();  // slot 0, 0x0050C650
    virtual void Build();  /* override slot 1, not yet matched, named after Graphics::MaterialEffectParamTemp::Build */
    virtual void ReadAttributes(wchar_t** attributes);  // override slot 2, matched, 0x0050A140
    MaterialParamSetTemp();
    void CreateInternalParams(void* out);
    void CreateParams(void* out);
    void AddInternalParam(unsigned int child);
    std::wstring name;  // +0x8 own, 4 files
    std::vector<unsigned int> unk24;  // +0x24 own, 4 files
    std::vector<unsigned int> params;  // +0x34 own, 5 files
};
}
