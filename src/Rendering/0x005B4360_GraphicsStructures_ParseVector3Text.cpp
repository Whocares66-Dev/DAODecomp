#include "WideStringStream.h"

// The text readers are __thiscall members of the stream-reading object
// (library: GraphicsStructures::*); this unit keeps its own declaration of that
// class until it has a header.
class GraphicsStructures {
public:
  void ReadVector3FromStream(WideStringStream *stream, float *out);
  void ParseVector3Text(const ECBase::ECString &text, float *out);
};

// FUNCTION: 0x005B4360
void GraphicsStructures::ParseVector3Text(const ECBase::ECString &text,
                                          float *out) {
  WideStringStream ss;
  ss.ResetWideStringStream(text);
  this->ReadVector3FromStream(&ss, out);
}
