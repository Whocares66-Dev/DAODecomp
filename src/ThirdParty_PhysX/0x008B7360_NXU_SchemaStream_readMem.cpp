namespace NXU {
struct NXU_FILE;
unsigned int nxu_fread(void* buffer, unsigned int size, unsigned int count, NXU_FILE* file);
class SchemaStream {
public:
    static void invalidate(SchemaStream* stream, const char* message);
    void readMem(const void* data, unsigned int size);
private:
    char pad0[0x14];
    NXU_FILE* file;
};
}

// FUNCTION: 0x008B7360
void NXU::SchemaStream::readMem(const void* data, unsigned int size)
{
    if (file && size) {
        if (!nxu_fread((void*)data, size, 1, file))
            invalidate(this, "Read failure loading NxuStream file.");
    }
}
