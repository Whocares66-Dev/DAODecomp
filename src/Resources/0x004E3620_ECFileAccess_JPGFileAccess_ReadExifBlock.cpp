void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace ECFileAccess {
class FileAccess {
public:
    void Read(void* buf, unsigned int size, int count);
};

class JPGFileAccess : public FileAccess {
public:
    static void __stdcall WriteExif(int arg);
    static void __stdcall WriteExifIfAny(int arg);
    bool ReadExifIfd(void* p, int offset);
    bool ReadExifBlock(unsigned int size);
};
}

// FUNCTION: 0x004E3620
bool ECFileAccess::JPGFileAccess::ReadExifBlock(unsigned int size)
{
    bool result = false;
    short* p = (short*)operator_new(size);
    if (p != 0) {
        Read(p, size, 1);
        result = false;
        if (*p == 0x4949) {
            result = ReadExifIfd(p, 8);
        }
        operator_delete(p);
    }
    return result;
}
