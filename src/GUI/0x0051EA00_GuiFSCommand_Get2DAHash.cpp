namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    int pad0;
    wchar_t buf[8];
    unsigned size;
    unsigned capacity;
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void Get2DAHash(GuiMovie* movie, const char* name);
};

unsigned int Crc32Wide(void* data, int length);

__forceinline unsigned HashWide(const std::wstring& s)
{
    unsigned size = s.size;
    void* data = s.capacity >= 8 ? *(void**)s.buf : (void*)s.buf;
    return Crc32Wide(data, size);
}

// FUNCTION: 0x0051EA00
void GuiFSCommand::Get2DAHash(GuiMovie* movie, const char* name)
{
    std::wstring key(name);
    unsigned crc = HashWide(((String*)&key)->ToLowerAscii());
    {
        struct FSValue {
            int type;
            double number;
        };
        FSValue v;
        v.type = 3;
        v.number = (double)crc;
        movie->SetFSCommandReturnValue((int)&v);
    }
}
