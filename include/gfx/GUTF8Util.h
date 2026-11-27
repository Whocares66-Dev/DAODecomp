#ifndef INC_GUTF8UTIL_H
#define INC_GUTF8UTIL_H

#include "GTypes.h"

class GUTF8Util;

class GUTF8Util {
public:
  static SPInt GSTDCALL GetLength(const char *putf8str, SPInt length = -1);

  static UInt32 GSTDCALL GetCharAt(SPInt index, const char *putf8str,
                                   SPInt length = -1);

  static SPInt GSTDCALL GetByteIndex(SPInt index, const char *putf8str,
                                     SPInt length = -1);

  static SPInt GSTDCALL GetEncodeStringSize(const wchar_t *pchar,
                                            SPInt length = -1);

  static void GSTDCALL EncodeString(char *pbuff, const wchar_t *pchar,
                                    SPInt length = -1);

  static void GSTDCALL DecodeString(wchar_t *pbuff, const char *putf8str,
                                    SPInt length = -1);

  static int GSTDCALL GetEncodeCharSize(UInt32 ucsCharacter);

  static void GSTDCALL EncodeChar(char *pbuffer, SPInt *poffset,
                                  UInt32 ucsCharacter);

  static UInt32 GSTDCALL DecodeNextChar(const char **putf8Buffer);
};

#endif
