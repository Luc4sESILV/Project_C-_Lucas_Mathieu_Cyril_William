#pragma once

#include "Option.h"

class AmericanOption : public Option {
public:
    explicit AmericanOption(double expiry);
    virtual ~AmericanOption() = default;

    bool isAmericanOption() const override;
};
