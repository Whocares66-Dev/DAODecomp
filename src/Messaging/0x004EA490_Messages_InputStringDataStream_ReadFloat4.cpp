namespace Messages {
void StreamReadFloat4(void* stream, void* out);

class InputStringDataStream {
public:
    int unk0;
    char InputStringDataStream_data[0x10];
    void ReadFloat4(void* out);
};
}

// FUNCTION: 0x004EA490
namespace Messages {
void InputStringDataStream::ReadFloat4(void* out) {
    StreamReadFloat4(&InputStringDataStream_data, out);
}
}
