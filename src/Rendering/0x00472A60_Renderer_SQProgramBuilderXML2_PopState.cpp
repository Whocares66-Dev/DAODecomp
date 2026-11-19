// Candidate for 0x00472A60 Renderer::SQProgramBuilderXML2::PopState.

namespace Renderer {

class ECList {
public:
    template<class T> int ListPopBack();
};

class SQProgramBuilderXML2 {
public:
    int PopState();
private:
    char pad0[0x14];
    ECList list;      // +0x14
    char pad1[4];
    int unk1C;        // +0x1C
};

}

// FUNCTION: 0x00472A60
int Renderer::SQProgramBuilderXML2::PopState()
{
    if (unk1C != 0)
        return list.ListPopBack<int>();
    return 3;
}
