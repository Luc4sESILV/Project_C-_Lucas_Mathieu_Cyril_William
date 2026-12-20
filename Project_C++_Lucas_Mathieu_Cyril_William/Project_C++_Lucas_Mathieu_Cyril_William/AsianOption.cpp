#include "AsianOption.h"

#include <cmath>
#include <stdexcept>
#include <utility>

double AsianOption::validateCalendar(const std::vector<double>& time_steps) {
    if (time_steps.empty()) {
        throw std::invalid_argument("Observation calendar must not be empty");
    }
    double previous = -1.0;
    for (double time : time_steps) {
        if (!std::isfinite(time) || time < 0.0 || time <= previous) {
            throw std::invalid_argument("Observation times must be finite, nonnegative and strictly increasing");
        }
        previous = time;
    }
    return time_steps.back();
}

AsianOption::AsianOption(std::vector<double> time_steps)
    : Option(validateCalendar(time_steps)), _time_steps(std::move(time_steps)) {
}

std::vector<double> AsianOption::getTimeSteps() const {
    return _time_steps;
}

double AsianOption::payoffPath(std::vector<double> path) const {
    if (path.size() != _time_steps.size()) {
        throw std::invalid_argument("Path size must match the observation calendar");
    }
    long double sum = 0.0L;
    for (double value : path) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("Path values must be finite");
        }
        sum += value;
    }
    const double average = static_cast<double>(sum / path.size());
    if (!std::isfinite(average)) {
        throw std::overflow_error("Path average is outside the numeric range");
    }
    return payoff(average);
}

bool AsianOption::isAsianOption() const {
    return true;
}
