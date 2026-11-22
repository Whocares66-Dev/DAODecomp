#include <string.h>
#include "TiXmlString.h"  // verified class header (tools/adopt.py)
struct TiXmlNode { int pad[6]; TiXmlString value; void SetValue(const char* str); };
// Assigns the supplied text to the node's value.
// FUNCTION: 0x008D5EE0
void TiXmlNode::SetValue(const char* str) { value.assign(str, (unsigned int)strlen(str)); }

