namespace Messages {
void StreamReadInt4(void* stream, void* out);

class InputStringDataStream {
public:
    int unk0;
    int InputStringDataStream_data;
    void ReadInt4(void* out);
};
}

// FUNCTION: 0x004EA470
namespace Messages {
void InputStringDataStream::ReadInt4(void* out) {
    StreamReadInt4(&InputStringDataStream_data, out);
}
}
