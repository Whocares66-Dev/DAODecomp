namespace std {
class wstring {
public:
    int pad[7];
    wstring substr(unsigned pos, unsigned count) const;
    ~wstring() throw();
};

template<class T>
class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    int FUN_004C1090(void* delims, unsigned pos);
    void Split(void* delims, void* out);
};
}

// FUNCTION: 0x004C4C20
void ECBase::ECString::Split(void* delims, void* out)
{
    std::vector<std::wstring>* o = (std::vector<std::wstring>*)out;
    unsigned start = 0;
    int found = FUN_004C1090(delims, 0);
    while (found != -1) {
        if (start < (unsigned)found) {
            o->push_back(((std::wstring*)this)->substr(start, found - start));
        }
        start = found + 1;
        found = FUN_004C1090(delims, start);
    }
    if (start < (unsigned)unk14) {
        o->push_back(((std::wstring*)this)->substr(start, 0xffffffff));
    }
}
