namespace std {
template<class C, class T> struct basic_istream {
    bool FUN_004D29D0();
    basic_istream& operator>>(unsigned short& v);
};
template<class T> struct vector {
};
template<> struct vector<unsigned short> {
    int unk0;
    unsigned short* first;
    unsigned short* last;
    unsigned short* end;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline unsigned int capacity() const { return first == 0 ? 0 : (unsigned int)(end - first); }
    void* insert(void* result, void* whereCont, unsigned short* wherePtr, unsigned short* value);
};
}

void _invalid_parameter_noinfo();

namespace GraphicsStructures {

// FUNCTION: 0x005B42A0
void __stdcall ReadUShortListFromStream(void* stream, void* ushortVector)
{
    std::basic_istream<wchar_t, int>* in = (std::basic_istream<wchar_t, int>*)stream;
    std::vector<unsigned short>* v = (std::vector<unsigned short>*)ushortVector;
    int result[2];
    unsigned short value;
    while (!in->FUN_004D29D0()) {
        in->operator>>(value);
        if (v->size() < v->capacity()) {
            unsigned short* p = v->last;
            *p = value;
            v->last = p + 1;
        } else {
            unsigned short* wherePtr = v->last;
            if (v->first > wherePtr) {
                _invalid_parameter_noinfo();
            }
            v->insert(result, v, wherePtr, &value);
        }
    }
}

}
