#pragma once

struct Inner
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
    Inner()
    {
        b = 0;
        a = 0;
        c = 0;
    }
};

class Container12
{
  public:
    Container12();
    ~Container12();
    Inner *data; // +0x0
};
