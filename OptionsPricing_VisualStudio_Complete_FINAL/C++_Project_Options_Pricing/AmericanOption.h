#pragma once

#include "Option.h"

class AmericanOption : public Option {
public:
    explicit AmericanOption(double expiry);
    virtual ~AmericanOption() {}

    bool isAmericanOption() const override;
};
