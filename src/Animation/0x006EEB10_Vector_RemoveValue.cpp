// Candidate for 0x006EEB10 Vector_RemoveValue.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
struct IterPair {
    unsigned a;
    unsigned b;
};
template<class A, class B>
IterPair* remove(void* outIterator, void* firstContainer, void* first, void* lastContainer, void* last, void* value);

template<class T>
struct vector {
    unsigned unk0;
    unsigned first;
    unsigned last;
    void erase(void* outIter, unsigned a, unsigned b, unsigned c, unsigned d);
    void Vector_RemoveValue(void* value);
};
}

void _invalid_parameter_noinfo();

namespace std {
// FUNCTION: 0x006EEB10
template<>
void vector<wstring>::Vector_RemoveValue(void* value) {
    unsigned d = last;
    if (first > d) {
        _invalid_parameter_noinfo();
    }
    unsigned e = last;
    if (first > e) {
        _invalid_parameter_noinfo();
    }
    unsigned f = first;
    if (f > last) {
        _invalid_parameter_noinfo();
    }
    IterPair it1;
    IterPair* r = remove<wstring, wstring>(&it1, this, (void*)f, this, (void*)e, value);
    IterPair it2;
    erase(&it2, r->a, r->b, (unsigned)this, d);
}
}
