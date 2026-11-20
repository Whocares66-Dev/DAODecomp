namespace std {
template<class C> class char_traits {
public:
    int unk;
};

template<class C, class T> class basic_istream {
public:
    bool FUN_004D29D0();
    void operator>>(float* value);
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline unsigned capacity() const { return first == 0 ? 0 : (unsigned)(end - first); }
    void* insert(void* result, void* whereCont, T* wherePtr, T* value);
};
}

void __cdecl _invalid_parameter_noinfo();

class GraphicsStructures {
public:
    static void __stdcall ReadFloatListFromStream(void* stream, void* floatVector);
};

struct FloatIterPair {
    int a;
    int b;
};

// FUNCTION: 0x005B4200
void __stdcall GraphicsStructures::ReadFloatListFromStream(void* stream, void* floatVector)
{
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream;
    std::vector<float>* v = (std::vector<float>*)floatVector;
    FloatIterPair iter;
    float value;
    while (!s->FUN_004D29D0()) {
        s->operator>>(&value);
        if (v->size() < v->capacity()) {
            float* p = v->last;
            *p = *&value;
            v->last = p + 1;
        } else {
            float* last = v->last;
            if (v->first > last) {
                _invalid_parameter_noinfo();
            }
            v->insert(&iter, v, last, &value);
        }
    }
}

