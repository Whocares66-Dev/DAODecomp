namespace ECBase {
class ECString {
public:
    void Assign(const void* src);
};
}

extern int DAT_00adef14;

namespace Graphics {
class IRenderableNode {
public:
    void GetUserParamName(void* out);
};
}

// FUNCTION: 0x00533060
void Graphics::IRenderableNode::GetUserParamName(void* out)
{
    ((ECBase::ECString*)out)->Assign((const void*)&DAT_00adef14);
}
