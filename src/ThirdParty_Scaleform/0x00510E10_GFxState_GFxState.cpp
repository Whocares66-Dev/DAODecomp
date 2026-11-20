class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
    GRefCountBaseImpl();
    void SetRefCountMode(int mode);
};
class GFxState : public GRefCountBaseImpl {
public:
    int unk10;
    virtual ~GFxState() throw();
    GFxState(int stateType);
};
// FUNCTION: 0x00510E10
GFxState::GFxState(int stateType)
{
    unk10 = stateType;
    SetRefCountMode(1);
}
