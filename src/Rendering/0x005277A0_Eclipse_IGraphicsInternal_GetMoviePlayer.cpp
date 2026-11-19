// Candidate for 0x005277A0 Eclipse::IGraphicsInternal::GetMoviePlayer.

namespace Eclipse {
class GraphicsSubobject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void * GetMoviePlayerObject();
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void * GetMoviePlayer();

    char pad0[0x58];
    GraphicsSubobject* subobject;
};
}

// FUNCTION: 0x005277A0
void * Eclipse::IGraphicsInternal::GetMoviePlayer()
{
    return subobject->GetMoviePlayerObject();
}
