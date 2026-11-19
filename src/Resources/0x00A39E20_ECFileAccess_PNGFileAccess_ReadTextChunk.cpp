namespace std {
class wstring {
public:
    int pad0[7];
    wstring(const char* text);
    ~wstring();
    void operator=(const wstring& other);
};
}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    void* handle;
    unsigned int Tell();
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
    unsigned long Read(void* buf, unsigned int size, unsigned int count);
};

class PNGFileAccess : public FileAccess {
public:
    bool FindTextChunk(void* keyString, unsigned int* outOffset);
    bool ReadTextChunk(void* keyword, std::wstring* out);
    int pad0[(0x448 - 8) / 4];
    unsigned char descriptionWritten;
};
}

extern void* operator_new(unsigned int size);
extern unsigned char DAT_00AF0460;

// FUNCTION: 0x00A39E20
bool ECFileAccess::PNGFileAccess::ReadTextChunk(void* keyword, std::wstring* out) {
    bool result = false;
    unsigned int savedPos = Tell();
    if (handle != (void*)-1 && descriptionWritten != 0) {
        unsigned int offset = 0;
        if (FindTextChunk(keyword, &offset) == true) {
            Seek(DAT_00AF0460, offset, 0);
            unsigned char hdr[8];
            Read(hdr, 8, 1);
            unsigned int size = hdr[0];
            size = (size << 8) + hdr[1];
            size = (size << 8) + hdr[2];
            size = (size << 8) + hdr[3];
            char* buf = (char*)operator_new(size + 1);
            Read(buf, size, 1);
            buf[size] = 0;
            keyword = (void*)*(int*)((char*)keyword + 0x14);
            {
                std::wstring tmp(buf + (int)keyword + 1);
                out->operator=(tmp);
            }
            result = true;
        }
    }
    Seek(DAT_00AF0460, savedPos, 0);
    return result;
}
