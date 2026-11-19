void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int compare(unsigned pos, unsigned n, const wchar_t* s, unsigned count) const;
    int pad0[5];
    unsigned len;
    unsigned cap;
};

template<class K, class V>
class map {
public:
    void* _Lbound(K* key);
    int unk0;
    void* head;
};
}

class InputModeGroup;

struct InputModeNode {
    int pad0[4];
    union {
        wchar_t inlineBuf[8];
        wchar_t* ptr;
    } key;
    unsigned len;
    unsigned cap;
};

class InputModes {
public:
    int* FindName(int* out, std::wstring* name);
    std::map<std::wstring, InputModeGroup> map;
};

// FUNCTION: 0x0088ECA0
int* InputModes::FindName(int* out, std::wstring* name)
{
    int A[2];
    A[1] = (int)map._Lbound(name);
    if (this == 0) {
        _invalid_parameter_noinfo();
    }
    A[0] = (int)this;
    InputModeNode* it = (InputModeNode*)A[1];
    int* src = 0;
    if (it != (InputModeNode*)map.head) {
        unsigned itLen = it->len;
        const wchar_t* key = (it->cap >= 8) ? it->key.ptr : (const wchar_t*)&it->key;
        if (name->compare(0, name->len, key, itLen) >= 0) {
            src = A;
        }
    }
    if (src == 0) {
        int B[2];
        B[1] = (int)map.head;
        B[0] = (int)this;
        src = B;
    }
    out[0] = src[0];
    out[1] = src[1];
    return out;
}
