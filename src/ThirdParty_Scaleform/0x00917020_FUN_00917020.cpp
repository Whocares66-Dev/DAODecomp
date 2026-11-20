class GZLibFile;
class Reader { public: int read(void* buffer, unsigned int size); };
class GZLibFile {
public:
    char pad0[0x10];
    Reader* unk10;
    int vfunction11(void* buffer, unsigned int size);
};

// FUNCTION: 0x00917020
int GZLibFile::vfunction11(void* buffer, unsigned int size)
{
    if (unk10 == 0)
        return -1;
    return unk10->read(buffer, size);
}
