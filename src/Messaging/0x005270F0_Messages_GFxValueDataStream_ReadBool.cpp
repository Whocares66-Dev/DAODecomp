// Candidate for 0x005270F0 Messages::GFxValueDataStream::ReadBool.

namespace Messages {
class GFxValueDataStream {
public:
    char pad0[4];
    char* values;
    unsigned int count;
    unsigned int index;
    void ReadBool(void* out);
};
}

// FUNCTION: 0x005270F0
namespace Messages {
void GFxValueDataStream::ReadBool(void* out)
{
    if (index < count) {
        *(unsigned char*)out = *(unsigned char*)(values + index * 0x10 + 8);
        index = index + 1;
    }
}
}
