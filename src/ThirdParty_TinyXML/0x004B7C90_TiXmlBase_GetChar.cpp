// Stand-ins for the game's TinyXML types.
extern int DAT_00AEED98[];
const char *FUN_004B76B0(const char *p, char *_value, int *length,
                         int encoding);

class TiXmlBase {
public:
  virtual ~TiXmlBase();
  virtual void vf04() = 0;
  virtual const char *Parse(const char *text, void *prevData, int encoding) = 0;
  static const char *GetChar(const char *p, char *_value, int *length,
                             int encoding);
};

// FUNCTION: 0x004B7C90
const char *TiXmlBase::GetChar(const char *p, char *_value, int *length,
                               int encoding) {
  if (encoding == 1)
    *length = DAT_00AEED98[(unsigned char)*p];
  else
    *length = 1;

  if (*length == 1) {
    if (*p == '&')
      return FUN_004B76B0(p, _value, length, encoding);
    *_value = *p;
    return p + 1;
  } else if (*length) {
    for (int i = 0; p[i] && i < *length; ++i)
      _value[i] = p[i];
    return p + (*length);
  }
  return 0;
}
