#pragma once
#include <string.h>
namespace std {
class wstring {
public:
    wstring(const wchar_t* text, unsigned int count);
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; };
    unsigned int size;
    unsigned int res;
};
}
namespace std {
template<class T>
class deque {
public:
    void push_back(T* value);
    int unk[9];
};
}

class DADM {
public:
class PacketBuffer {
public:
    PacketBuffer() throw();
    void Free();
    unsigned int ReadDword();
    unsigned char ReadByte();
    void ReadWChars(void* dest, unsigned int count);
    void WriteDword(unsigned int value);
    void WriteByte(unsigned char value);
    void WriteBytes(void* src, unsigned int length);
    void WriteWChars(void* src, unsigned int count);
    bool Allocate(unsigned int size);
    PacketBuffer* Append(void* data, unsigned int length);
    std::wstring* ReadWString(std::wstring* out);
    void WriteWString(const std::wstring& str);
    union { int unk0; void* data; };
    union { unsigned char* cursor; unsigned int* dwordCursor; int unk4; };
    union { int unk8; unsigned int size; };
    union { int consumed; int count; int unkC; };
};
    bool SendToControlSocket(void* data, unsigned int length);
    bool SendConfiguration(const std::wstring& idString);
    bool QueueDownloadRequest(void* s1, void* s2, void* s3, void* s4, bool flag);
    char pad0[0x168];
    std::deque<unsigned int> queue;
};
