namespace NXU {
class NXU_FILE {
public:
    int write(void* buffer, unsigned int size, unsigned int count);
};
unsigned int nxu_fwrite(void* buffer, unsigned int size, unsigned int count, NXU_FILE* file);
}
// FUNCTION: 0x008C1A40 NXU::nxu_fwrite
unsigned int NXU::nxu_fwrite(void* buffer, unsigned int size, unsigned int count, NXU_FILE* file) {
    unsigned int result = 0;
    if (file != 0) {
        result = file->write(buffer, size, count);
    }
    return result;
}
