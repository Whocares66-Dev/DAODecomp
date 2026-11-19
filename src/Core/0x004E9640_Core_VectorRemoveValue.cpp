namespace std {
template<class T> struct vector {
    typedef T* iterator;
    void erase(void* result, void* a, void* b, void* c, void* d);
};
struct RemovePair {
    void* first;
    void* last;
};
template<class I, class T> void* remove(void* result, void* c1, void* f, void* c2, void* l, T value);
}

void __cdecl _invalid_parameter_noinfo();

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    template<class T> void VectorRemoveValue(T value);
};

// FUNCTION: 0x004E9640
template<class T> void Core::VectorRemoveValue(T value)
{
    unsigned int last = this->end;
    if ((unsigned int)this->begin > last) {
        _invalid_parameter_noinfo();
    }
    unsigned int e = this->end;
    if ((unsigned int)this->begin > e) {
        _invalid_parameter_noinfo();
    }
    unsigned int b = this->begin;
    if (b > (unsigned int)this->end) {
        _invalid_parameter_noinfo();
    }
    std::RemovePair r;
    std::RemovePair e2;
    std::RemovePair* p = (std::RemovePair*)std::remove<std::vector<void*>::iterator, void*>(&r, this, (void*)b, this, (void*)e, value);
    ((std::vector<unsigned int>*)this)->erase(&e2, p->first, p->last, this, (void*)last);
}

template void Core::VectorRemoveValue<void*>(void*);
