#include <string.h>

int FUN_004B5940(char* buf, unsigned size, const char* fmt, ...);

namespace NXU {

class TiXmlString {
public:
    struct Rep { unsigned size; unsigned capacity; char str[1]; };
    Rep* rep_;
    TiXmlString& append(const char* str, unsigned len);
    unsigned length() const { return rep_->size; }
    const char* c_str() const { return rep_->str; }
    char operator[](unsigned i) const { return rep_->str[i]; }
    TiXmlString& operator+=(char c) { return append(&c, 1); }
};

class TiXmlBase {
public:
    struct Entity {
        const char* str;
        unsigned int strLength;
        char chr;
    };
    static Entity entity[5];
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
    static void PutString(const TiXmlString& str, TiXmlString* outString);
};

}

// FUNCTION: 0x008D63E0
void NXU::TiXmlBase::PutString(const TiXmlString& str, TiXmlString* outString)
{
    int i = 0;
    while (i < (int)str.length()) {
        unsigned char c = (unsigned char)str[i];
        if (c == '&' && i < ((int)str.length() - 2) && str[i + 1] == '#' && str[i + 2] == 'x') {
            while (i < (int)str.length() - 1) {
                outString->append(str.c_str() + i, 1);
                ++i;
                if (str[i] == ';') break;
            }
        } else if (c == '&') {
            outString->append(entity[0].str, entity[0].strLength);
            ++i;
        } else if (c == '<') {
            outString->append(entity[1].str, entity[1].strLength);
            ++i;
        } else if (c == '>') {
            outString->append(entity[2].str, entity[2].strLength);
            ++i;
        } else if (c == '\"') {
            outString->append(entity[3].str, entity[3].strLength);
            ++i;
        } else if (c == '\'') {
            outString->append(entity[4].str, entity[4].strLength);
            ++i;
        } else if (c < 32) {
            char buf[32];
            FUN_004B5940(buf, sizeof(buf), "&#x%02X;", (unsigned)(c & 0xff));
            outString->append(buf, strlen(buf));
            ++i;
        } else {
            *outString += (char)c;
            ++i;
        }
    }
}
