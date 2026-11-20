namespace NXU {
struct NXU_FILE;
unsigned int nxu_fwrite(void* buffer, unsigned int size, unsigned int count, NXU_FILE* file);
class SchemaStream {
public:
    static void invalidate(SchemaStream* stream, const char* message);
    void writeMem(const void* data, unsigned int size);
private:
    char pad0[0x14];
    NXU_FILE* file;
};
}

// FUNCTION: 0x008B7320
void NXU::SchemaStream::writeMem(const void* data, unsigned int size)
{
    if (file && size) {
        if (!nxu_fwrite((void*)data, size, 1, file))
            invalidate(this, "Write failure saving NxuStream data");
    }
}
