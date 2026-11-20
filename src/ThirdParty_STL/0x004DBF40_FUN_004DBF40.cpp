extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* unk0;
    T* first;
    T* last;
    T* end;
    void resize(unsigned int, T);
    __forceinline T* data() {
        T* p = first;
        if (!p || last - p == 0) return 0;
        if (p > last) _invalid_parameter_noinfo();
        if (p >= last) _invalid_parameter_noinfo();
        return p;
    }
};
}
namespace Gff4 {
class File {
public:
    char pad0[0x30];
    void* unk30;
    unsigned int ComputeHeaderSize();
    bool AssignBlockOffsets(void*, unsigned int*, unsigned int*);
    bool WriteHeader(void*);
    bool WriteBlock(void*, unsigned int, unsigned char*, unsigned int);
    bool FUN_004DBF40(std::vector<unsigned char>*);
};
}
// Serializes the file into a byte vector.
// FUNCTION: 0x004DBF40
bool Gff4::File::FUN_004DBF40(std::vector<unsigned char>* out) {
    unsigned int header = ComputeHeaderSize();
    unsigned int start;
    unsigned int end = 0;
    AssignBlockOffsets(unk30, &start, &end);
    out->resize(end + header, 0xff);
    WriteHeader(out->data());
    WriteBlock(unk30, 0, out->data() + header, end);
    return true;
}

