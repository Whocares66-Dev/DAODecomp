class GRefCountBaseImpl {
public:
    int pad[3];
    virtual ~GRefCountBaseImpl() throw();
};

template<class T>
class GFxLogBase {
public:
    int pad[3];
    virtual ~GFxLogBase() throw() {}
};

class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> {
public:
    virtual ~GFxCharacter() throw();
};

// FUNCTION: 0x0097B780
GFxCharacter::~GFxCharacter() throw() {
}
