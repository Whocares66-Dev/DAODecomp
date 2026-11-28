class GFxVertexInterface
{
  public:
    virtual ~GFxVertexInterface()
    {
    }
};

extern GFxVertexInterface DAT_00C3FC38;

extern GFxVertexInterface DAT_00C3FC40;

// FUNCTION: 0x00AD9260
void FUN_00AD9260()
{
    DAT_00C3FC38.~GFxVertexInterface();
}

// FUNCTION: 0x00AD9280
void FUN_00AD9280()
{
    DAT_00C3FC40.~GFxVertexInterface();
}
