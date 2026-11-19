namespace Messages {
void StreamReadInt2(void* stream, void* out);

class InputStringDataStream {
public:
    int unk0;
    int unk4;
    void ReadInt2(void* out);
};
}

// FUNCTION: 0x004EA450
namespace Messages {
void InputStringDataStream::ReadInt2(void* out) {
    StreamReadInt2(&unk4, out);
}
}
