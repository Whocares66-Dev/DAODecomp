#include <string.h>

typedef unsigned int size_type;

class TiXmlString {
public:
    ~TiXmlString();
    TiXmlString& assign(const char* str, size_type len);
    TiXmlString& operator=(const char* copy);
    static char nullrep_[12];
    char* rep_;
};

// FUNCTION: 0x004B5320
TiXmlString& TiXmlString::operator=(const char* copy) {
    return assign(copy, (size_type)strlen(copy));
}
