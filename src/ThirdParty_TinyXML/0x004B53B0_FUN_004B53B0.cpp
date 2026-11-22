#include <string.h>
#include "TiXmlString.h"  // verified class header (tools/adopt.py)
inline TiXmlString& TiXmlString::operator=(const char* str) { return assign(str, (unsigned int)strlen(str)); }
struct TiXmlNode { int pad[6]; TiXmlString value; void SetValue(const char* str); };
// Assigns the supplied text to the node's value.
// FUNCTION: 0x004B53B0
void TiXmlNode::SetValue(const char* str) { value = str; }

