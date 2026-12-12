#ifndef INPUT_INPUTBINDING_H
#define INPUT_INPUTBINDING_H

#include "InputWord.h"

class InputBinding
{
  public:
    InputBinding();
    InputBinding(int key);
    InputBinding(int key1, int key2);

    InputWord *FirstKey(InputWord *out);
    InputWord *SecondKey(InputWord *out);

    InputWord firstKey;
    InputWord secondKey;
    bool hasFirstKey;
    bool hasSecondKey;
};

#endif
