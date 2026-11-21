#include <string.h>

class GFile {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int Tell();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual int Read(void* destination, int count);
};

class GFxStream {
public:
    virtual ~GFxStream() throw();
    char pad04[0xc];
    GFile* file;
    char pad14[0x14];
    unsigned pos;
    unsigned size;
    int offset;
    char* buffer;
    int capacity;
    char storage[0x200];

    bool FUN_00915C40(int requested);
};

// Compacts unread bytes, refills the buffer from the file and zero-fills a short read.
// FUNCTION: 0x00915C40
bool GFxStream::FUN_00915C40(int requested) {
    bool result;
    if (size == 0 && file)
        offset = file->Tell();

    if (pos < size) {
        memmove(buffer, buffer + pos, size - pos);
        size -= pos;
        pos = 0;
    } else {
        size = pos = 0;
    }

    if (file) {
        int available = capacity - size;
        int n = file->Read(buffer + size, available);
        if (n < available) {
            if (n > 0) {
                size += n;
                offset += n;
            }
            memset(buffer + size, 0, capacity - size);
        } else {
            size += n;
            offset += n;
        }
        result = n >= requested;
    } else {
        buffer = storage;
        capacity = sizeof(storage);
        memset(storage, 0, sizeof(storage));
        offset += capacity;
        pos = 0;
        size = capacity;
        result = false;
    }
    return result;
}
