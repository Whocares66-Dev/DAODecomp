#pragma once
#include "std/logic_error.h"

namespace std {
class length_error : public logic_error {
public:
    explicit length_error(const string& message);
    length_error(const length_error& other);
};
}
