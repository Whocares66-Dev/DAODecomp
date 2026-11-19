#include <stddef.h>

void* __cdecl memmove(void* dst, const void* src, size_t count);

class TiXmlString {
public:
    struct Rep {
        size_t size;
        size_t capacity;
    };
    void reserve(size_t cap);
    size_t size() const { return rep_->size; }
    size_t capacity() const { return rep_->capacity; }
    char* start() const { return (char*)(rep_ + 1); }
    void set_size(size_t sz) { rep_->size = sz; }
    TiXmlString& append(const char* str, size_t len);
    Rep* rep_;
};

// FUNCTION: 0x004B52D0
TiXmlString& TiXmlString::append(const char* str, size_t len) {
    size_t newsize = size() + len;
    if (newsize > capacity()) {
        reserve(newsize + capacity());
    }
    memmove(start() + size(), str, len);
    set_size(newsize);
    start()[newsize] = '\0';
    return *this;
}
