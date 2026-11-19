// Candidate for 0x005B4160 GraphicsStructures::ReadIntListFromStream.

namespace std {
template<class C> struct char_traits { };
template<class C, class T> class basic_istream {
public:
    bool FUN_004D29D0();
    void* operator>>(unsigned int& value);
};
}

class IntVectorStandIn {
public:
    int unk0;
    unsigned int* first;
    unsigned int* end;
    unsigned int* cap;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(end - first); }
    __forceinline unsigned int capacity() const { return first == 0 ? 0 : (unsigned int)(cap - first); }
    void* insert(void* result, void* container, void* where, void* value);
};

void _invalid_parameter_noinfo();

// FUNCTION: 0x005B4160
void __stdcall ReadIntListFromStream(void* stream, void* intVector)
{
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream;
    IntVectorStandIn* v = (IntVectorStandIn*)intVector;
    unsigned int value;
    void* tmp[2];
    while (!s->FUN_004D29D0()) {
        s->operator>>(value);
        if (v->size() < v->capacity()) {
            unsigned int* e = v->end;
            *e = value;
            v->end = e + 1;
        } else {
            unsigned int* where = v->end;
            if (v->first > where) {
                _invalid_parameter_noinfo();
            }
            v->insert(tmp, v, where, &value);
        }
    }
}
