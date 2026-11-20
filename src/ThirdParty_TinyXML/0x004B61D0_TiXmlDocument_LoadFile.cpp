#include <stdio.h>
#include <string.h>

void* operator_new(unsigned int size);
void operator_delete(void* p);

class TiXmlString {
public:
    char* rep_;
    TiXmlString() : rep_((char*)nullrep_) {}
    ~TiXmlString() {
        if (rep_ != (char*)nullrep_) {
            operator_delete(rep_);
        }
    }
    void reserve(unsigned int n);
    TiXmlString& append(const char* str, size_t len);
    static char nullrep_[12];
};

class TiXmlNode {
public:
    virtual ~TiXmlNode();
    virtual void vf04();
    void Clear();
};

class TiXmlDocument : public TiXmlNode {
public:
    int row;
    int col;
    char pad0[0x2c - 12];
    bool error;
    virtual ~TiXmlDocument() throw();
    virtual void vf04();
    virtual const char* Parse(const char* text, void* prevData, int encoding);
    bool LoadFile(FILE* file, int encoding);
    void SetError(int err, const char* loc, void* data, int enc);
};

// FUNCTION: 0x004B61D0
bool TiXmlDocument::LoadFile(FILE* file, int encoding)
{
    if (!file) {
        SetError(2, 0, 0, 0);
        return false;
    }
    Clear();
    col = -1;
    row = -1;
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    if (length <= 0) {
        SetError(0xd, 0, 0, 0);
        return false;
    }
    TiXmlString data;
    data.reserve(length);
    char* buf = (char*)operator_new(length + 1);
    buf[0] = 0;
    if (fread(buf, length, 1, file) != 1) {
        operator_delete(buf);
        SetError(2, 0, 0, 0);
        return false;
    }
    const char* lastPos = buf;
    const char* p = buf;
    buf[length] = 0;
    while (*p) {
        if (*p == 0xa) {
            data.append(lastPos, (p - lastPos + 1));
            p++;
            lastPos = p;
        } else if (*p == 0xd) {
            if (p - lastPos > 0) {
                data.append(lastPos, p - lastPos);
            }
            char nl = 0xa;
            data.append(&nl, 1);
            if (p[1] == 0xa) {
                p += 2;
                lastPos = p;
            } else {
                p++;
                lastPos = p;
            }
        } else {
            ++p;
        }
    }
    if (p - lastPos) {
        data.append(lastPos, p - lastPos);
    }
    operator_delete(buf);
    Parse(data.rep_ + 8, 0, encoding);
    if (error) {
        return false;
    }
    return true;
}
