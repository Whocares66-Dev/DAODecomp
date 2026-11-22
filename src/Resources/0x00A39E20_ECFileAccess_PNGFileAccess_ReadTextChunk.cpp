// The shared declaration omits the narrow-text constructor and copy assignment.
// Add those overloads after the allocator field while retaining the shared layout.
#define unk0 unk0; wstring(const char* text); wstring& operator=(const wstring& other)
#include "ECFileAccess/FileAccess.h"
#undef unk0

namespace ECFileAccess {
class PNGFileAccess : public FileAccess {
public:
    bool FindTextChunk(void* keyString, unsigned int* outOffset);
    bool ReadTextChunk(void* keyword, std::wstring* out);
    int pad0[(0x448 - sizeof(FileAccess)) / 4];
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
