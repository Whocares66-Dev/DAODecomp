#pragma once

namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring {
    int pad[7];
    wstring();
    ~wstring();

};
#endif

}

namespace std {
template<class T> struct vector;
}

namespace std {

#if !defined(DAO_DECL_VECTOR_ITERATOR) || defined(vector_iterator) || defined(std) || defined(ECBase)
#if !defined(vector_iterator) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR_ITERATOR
#endif
template<class T> struct vector_iterator {
    vector<T>* container;
    T* ptr;
    inline T& operator*() const;
    inline vector_iterator& operator++();
    inline bool operator!=(const vector_iterator& o) const;
};
#endif

}

namespace std {

#if !defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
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
#endif

}

namespace Graphics {

#if !defined(DAO_DECL_MATERIALBUILDERTEMP) || defined(MaterialBuilderTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialBuilderTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALBUILDERTEMP
#endif
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t**) = 0;
    virtual unsigned GetKind();
    int pad0[1];
};
#endif

}

namespace Graphics {

#if !defined(DAO_DECL_MATERIALPARAMSETTEMP) || defined(MaterialParamSetTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialParamSetTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAMSETTEMP
#endif
class MaterialParamSetTemp : public Graphics::MaterialBuilderTemp {
public:
    virtual ~MaterialParamSetTemp();  // slot 0, 0x0050C650
    virtual void Build();  /* override slot 1, not yet matched, named after Graphics::MaterialEffectParamTemp::Build */
    virtual void ReadAttributes(const wchar_t** attributes);  // override slot 2, matched, 0x0050A140
    MaterialParamSetTemp();
    void CreateInternalParams(void* out);
    void CreateParams(void* out);
    void AddInternalParam(unsigned int child);
    std::wstring name;  // +0x8 own, 4 files
    std::vector<unsigned int> unk24;  // +0x24 own, 4 files
    std::vector<unsigned int> params;  // +0x34 own, 5 files
};
#endif

}
