#ifndef INPUT_INPUTBINDING_H
#define INPUT_INPUTBINDING_H

class InputWord;

class InputBinding
{
  public:
    InputBinding();
    InputBinding(int key);
    InputBinding(int key1, int key2);

    InputWord *FirstKey(InputWord *out);
    InputWord *SecondKey(InputWord *out);

    int firstKey;
    int secondKey;
    unsigned char hasFirstKey;
    unsigned char hasSecondKey;
};

#endif
