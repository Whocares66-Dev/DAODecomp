namespace InputMapper {
struct KeyRecord;
}

namespace std {
template<class K, class V> struct map {
    int unk0;
    int unk4;
    int* find(int* out, const K* key);
};
}

namespace InputMapper {

class KeyRecordMap : public std::map<int, KeyRecord> {
public:
    void* Get(unsigned* code);
};

}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00880FF0
void* InputMapper::KeyRecordMap::Get(unsigned* code)
{
    int out[2];
    int* p = find(out, (const int*)code);
    int* a = (int*)p[0];
    int b = p[1];
    int c = unk4;

    if (a == 0 || a != (int*)this)
        _invalid_parameter_noinfo();
    if (b != c) {
        if (a == 0)
            _invalid_parameter_noinfo();
        if (b == a[1])
            _invalid_parameter_noinfo();
        return (void*)(b + 0x10);
    }
    return (void*)((char*)this + 0x10);
}
