namespace Messages {
class GFxValueDataStream {
public:
    int unk0;
    void* values;
    unsigned int count;
    unsigned int index;
    void ReadFloat(void* out);
};
}

// FUNCTION: 0x00527260
namespace Messages {
void GFxValueDataStream::ReadFloat(void* out) {
    unsigned int i = index;
    if (i < count) {
        *(float*)out = (float)*(double*)((char*)values + i * 16 + 8);
        index = index + 1;
    }
}
}
