#pragma once

#include "eode/types.hpp"
#include "eode/validator.hpp"

namespace eode {

class DispatchPolicy {
public:
    DispatchCommand evaluate(const SystemInputs& inputs) const;
};

class EmsController {
public:
    DispatchCommand evaluate(const SystemInputs& inputs) const;

private:
    DataValidator validator_;
    DispatchPolicy policy_;
};

}  // namespace eode
