namespace NXU {
class NXU_FILE {
public:
  int read(void *buffer, unsigned int size, unsigned int count);
};
} // namespace NXU
// FUNCTION: 0x008C1A20
unsigned int FUN_008C1A20(void *buffer, unsigned int size, unsigned int count,
                          NXU::NXU_FILE *file) {
  unsigned int result = 0;
  if (file != 0) {
    result = file->read(buffer, size, count);
  }
  return result;
}
