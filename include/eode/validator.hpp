#pragma once

#include "eode/types.hpp"

namespace eode {

class DataValidator {
public:
    ValidationResult validate(const SystemInputs& inputs) const;
};

}  // namespace eode
