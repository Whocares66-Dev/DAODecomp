#ifndef INPUT_INPUTBINDING_H
#define INPUT_INPUTBINDING_H

class InputBinding
{
  public:
    InputBinding();
    InputBinding(int key);
    InputBinding(int key1, int key2);

    int *FirstKey(int *out);
    int *SecondKey(int *out);

    int firstKey;
    int secondKey;
    unsigned char hasFirstKey;
    unsigned char hasSecondKey;
};

#endif
