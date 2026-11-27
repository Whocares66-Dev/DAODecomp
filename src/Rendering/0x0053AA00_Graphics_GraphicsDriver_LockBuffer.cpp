class BufferStandIn {
public:
  virtual ~BufferStandIn();
  virtual void slot1();
  virtual void *slot2(int offset, int size, unsigned int flags);
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual int slot6();
  virtual int slot7();
  int pad0[(0x0C - 4) / 4];
  int size;
  int offset;
  unsigned int flags;
  unsigned char locked;
};

namespace Graphics {
class GraphicsDriver {
public:
  virtual void *LockBuffer(void *buffer, int offset, int size,
                           unsigned int flags);
};
} // namespace Graphics

// FUNCTION: 0x0053AA00
void *Graphics::GraphicsDriver::LockBuffer(void *buffer, int offset, int size,
                                           unsigned int flags) {
  BufferStandIn *b = (BufferStandIn *)buffer;
  if ((flags & 2) != 0 && b->locked == 0) {
    b->flags = flags;
    b->size = size;
    b->offset = offset;
    return (void *)(b->slot6() + offset);
  }
  return b->slot2(offset, size, flags);
}
