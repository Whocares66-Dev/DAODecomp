#pragma once

struct Token;
class GFxTextFormat;
template <class T> struct GArrayDataBase;

template <class T> class CSSHandler {
public:
  virtual ~CSSHandler() {}
  // Callback signatures and slot order from the matched wide CSS parser.
  virtual void OnSelector(Token *selector,
                          GArrayDataBase<GFxTextFormat *> *formats) = 0;
  virtual void OnEndRule(GArrayDataBase<GFxTextFormat *> *formats) = 0;
  virtual void OnDeclaration(Token *property, GArrayDataBase<Token> *values,
                             GArrayDataBase<GFxTextFormat *> *formats) = 0;

  CSSHandler<T> *DeletingDestructor(unsigned char flags);
};
