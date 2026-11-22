#include <stdlib.h>
#include <string.h>
struct GASEnvironment;
struct RefObj { char* text; int pad[2]; int refs; int pad2; unsigned len; void FUN_009802B0(); };
struct GASValue { RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const; };
struct TextRef { char** text; bool FUN_0091F920(const char*); };
struct ScaleformObject {
 char pad[32]; unsigned color : 24; unsigned alpha : 8; char pad24[6]; unsigned short flags;
 __forceinline void SetColor(unsigned c) { color = c; flags |= 1; }
 void FUN_009A0C20(const char*, unsigned);
 void FUN_009A0E20(unsigned char);
 void FUN_009A0E80(unsigned char);
 void FUN_009A0280(unsigned char);
 void FUN_009A02A0(unsigned char);
 void FUN_00985A50(float);
 void FUN_00985A80(float);
};
struct Paragraph { char pad[22]; short indent; char pad18[2]; unsigned short left : 16; unsigned short right : 16; char pad1e[2]; int align; char pad24[6]; unsigned short flags;
 __forceinline void SetLeft(float v) { left = (unsigned)v; flags |= 0x10; }
 __forceinline void SetRight(float v) { right = (unsigned)v; flags |= 0x20; }
 __forceinline void SetIndent(float v) { indent = (short)v; flags |= 4; }
 __forceinline void SetAlign(int v) { flags |= 1; align = v; }
 };
struct Format { char pad[0x30]; ScaleformObject text; Paragraph para; };
struct CSSTextFormatLoader { void* vftable; GASEnvironment* env; Format* format; void FUN_009AD710(TextRef*, GASValue*, int); };
// Applies a CSS property to the current text format.
// FUNCTION: 0x009AD710
void CSSTextFormatLoader::FUN_009AD710(TextRef* key, GASValue* value, int unused) {
 RefObj* ref; value->FUN_00983980(&ref, env, -1);
 const char* text = ref->text; char* end = 0; unsigned len = ref->len;
 char* name = *key->text;
 if (!strcmp(name,"color")) { format->text.SetColor(strtol(text+1,&end,16)); }
 else if (!strcmp(name,"display")) { }
 else if (!strcmp(name,"fontFamily")) format->text.FUN_009A0C20(text,len);
 else if (key->FUN_0091F920("fontSize")) format->text.FUN_00985A80((float)strtod(text,&end));
 else if (key->FUN_0091F920("fontStyle")) { if (!strncmp("normal",text,len < 4 ? len : 4)) format->text.FUN_009A0E80(0); else if (!strncmp("italic",text,len < 9 ? len : 9)) format->text.FUN_009A0E80(1); }
 else if (key->FUN_0091F920("fontWeight")) { if (!strncmp("normal",text,len < 6 ? len : 6)) format->text.FUN_009A0E20(0); else if (!strncmp("bold",text,len < 4 ? len : 4)) format->text.FUN_009A0E20(1); }
 else if (key->FUN_0091F920("kerning")) { if (!strncmp("true",text,len < 4 ? len : 4)) format->text.FUN_009A02A0(0); else if (!strncmp("false",text,len < 5 ? len : 5)) format->text.FUN_009A02A0(1); }
 else if (key->FUN_0091F920("letterSpacing")) format->text.FUN_00985A50((float)strtod(text,&end));
 else if (key->FUN_0091F920("marginLeft")) { format->para.SetLeft((float)strtod(text,&end)); }
 else if (key->FUN_0091F920("marginRight")) { format->para.SetRight((float)strtod(text,&end)); }
 else if (key->FUN_0091F920("textAlign")) { if (!strncmp("left",text,len < 4 ? len : 4)) { format->para.SetAlign(0); } else if (!strncmp("center",text,len < 6 ? len : 6)) { format->para.SetAlign(3); } else if (!strncmp("right",text,len < 5 ? len : 5)) { format->para.SetAlign(1); } else if (!strncmp("justify",text,len < 7 ? len : 7)) { format->para.SetAlign(2); } }
 else if (key->FUN_0091F920("textDecoration")) { if (!strncmp("none",text,len < 4 ? len : 4)) format->text.FUN_009A0280(0); else if (!strncmp("underline",text,len < 9 ? len : 9)) format->text.FUN_009A0280(1); }
 else if (key->FUN_0091F920("textIndent")) { format->para.SetIndent((float)strtod(text,&end)); }
 RefObj* release = ref; if (--release->refs == 0) release->FUN_009802B0();
}


