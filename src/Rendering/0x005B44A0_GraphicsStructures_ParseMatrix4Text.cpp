#include "WideStringStream.h"

// The text readers are __thiscall members of the stream-reading object
// (library: GraphicsStructures::*); this unit keeps its own declaration of that
// class until it has a header.
class GraphicsStructures {
public:
  void ReadMatrix4FromStream(WideStringStream *stream, float *out);
  void ParseMatrix4Text(const ECBase::ECString &text, float *out);
};

// FUNCTION: 0x005B44A0
void GraphicsStructures::ParseMatrix4Text(const ECBase::ECString &text,
                                          float *out) {
  WideStringStream ss;
  ss.ResetWideStringStream(text);
  this->ReadMatrix4FromStream(&ss, out);
}
