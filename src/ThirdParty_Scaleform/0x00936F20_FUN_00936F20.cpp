struct BufferState { unsigned char* current; int pad4; unsigned char* end; void FUN_00925520(); };
struct ScaleformWriter { int pad0[2]; BufferState buffer; void FUN_00936F20(unsigned char* value); };
// FUNCTION: 0x00936F20
void ScaleformWriter::FUN_00936F20(unsigned char* value) {
    buffer.current += 0x10;
    if (buffer.current >= buffer.end) buffer.FUN_00925520();
    unsigned char* record = buffer.current;
    if (record) {
        unsigned char byte = *value;
        *record = 2;
        record[4] = byte;
    }
}
