void __cdecl _invalid_parameter_noinfo();

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> struct vector;
template<class T> struct vector_iterator {
    vector<T>* container;
    T* ptr;
    inline T& operator*() const;
    inline vector_iterator& operator++();
    inline bool operator!=(const vector_iterator& o) const;
};
template<class T> struct vector {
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
template<class T> inline unsigned int vector<T>::size() const {
    return first == 0 ? 0 : (unsigned int)(last - first);
}
template<class T> inline unsigned int vector<T>::capacity() const {
    return first == 0 ? 0 : (unsigned int)(capEnd - first);
}
template<class T> inline void vector<T>::push_back(const T& v) {
    if (size() < capacity()) {
        T* p = last;
        *p = v;
        last = p + 1;
    } else {
        insert(end(), v);
    }
}
template<class T> inline vector_iterator<T> vector<T>::begin() {
    T* p = first;
    if (p > last) {
        _invalid_parameter_noinfo();
    }
    vector_iterator<T> it;
    it.container = this;
    it.ptr = p;
    return it;
}
template<class T> inline vector_iterator<T> vector<T>::end() {
    T* e = last;
    if (first > e) {
        _invalid_parameter_noinfo();
    }
    vector_iterator<T> it;
    it.container = this;
    it.ptr = e;
    return it;
}
template<class T> inline T& vector_iterator<T>::operator*() const {
    if (ptr >= container->last) {
        _invalid_parameter_noinfo();
    }
    return *ptr;
}
template<class T> inline vector_iterator<T>& vector_iterator<T>::operator++() {
    if (ptr >= container->last) {
        _invalid_parameter_noinfo();
    }
    ptr++;
    return *this;
}
template<class T> inline bool vector_iterator<T>::operator!=(const vector_iterator& o) const {
    if (container != o.container) {
        _invalid_parameter_noinfo();
    }
    return ptr != o.ptr;
}
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int pad0[1];
};

class MaterialInternalParamTemp {
public:
    unsigned int CreateParam();
};

class MaterialParamSetTemp : public MaterialBuilderTemp {
public:
    MaterialParamSetTemp();
    virtual ~MaterialParamSetTemp();
    virtual void Build();
    virtual void ReadAttributes();
    void CreateInternalParams(void* out);
    std::wstring name;
    std::vector<unsigned int> unk24;
    std::vector<unsigned int> params;
};
}

// FUNCTION: 0x0050BEF0
void Graphics::MaterialParamSetTemp::CreateInternalParams(void* out)
{
    std::vector<unsigned int>* dst = (std::vector<unsigned int>*)out;
    for (std::vector_iterator<unsigned int> it = params.begin(); it != params.end(); ++it) {
        unsigned int v = ((MaterialInternalParamTemp*)*it)->CreateParam();
        dst->push_back(v);
    }
}
