#include "WideStringStream.h"

// The text readers are __thiscall members of the stream-reading object
// (library: GraphicsStructures::*); this unit keeps its own declaration of that
// class until it has a header.
class GraphicsStructures {
public:
  void ReadIntAndVector3FromStream(WideStringStream *stream, void *out);
  void ParseIntAndVector3Text(const ECBase::ECString &text, void *out);
};

// FUNCTION: 0x005B4720
void GraphicsStructures::ParseIntAndVector3Text(const ECBase::ECString &text,
                                                void *out) {
  WideStringStream ss;
  ss.ResetWideStringStream(text);
  this->ReadIntAndVector3FromStream(&ss, out);
}
