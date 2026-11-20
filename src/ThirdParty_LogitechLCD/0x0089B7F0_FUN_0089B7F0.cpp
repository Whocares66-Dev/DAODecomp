class CLCDGfx {
public:
    virtual ~CLCDGfx();
    void Shutdown();
};

// FUNCTION: 0x0089B7F0
CLCDGfx::~CLCDGfx() { Shutdown(); }
