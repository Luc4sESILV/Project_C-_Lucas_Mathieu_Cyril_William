#include "AsianOption.h"

#include <stdexcept>

namespace {

// Verifie les dates (positives, strictement croissantes) et renvoie la derniere,
// qui sert d'echeance a l'option.
double checkTimeSteps(const std::vector<double>& timeSteps)
{
    if (timeSteps.empty()) {
        throw std::invalid_argument("AsianOption: time steps cannot be empty");
    }
    double previous = 0.0;
    for (std::size_t k = 0; k < timeSteps.size(); ++k) {
        if (timeSteps[k] <= previous) {
            throw std::invalid_argument("AsianOption: time steps must be positive and strictly increasing");
        }
        previous = timeSteps[k];
    }
    return timeSteps.back();
}

} // namespace

AsianOption::AsianOption(const std::vector<double>& timeSteps)
    : Option(checkTimeSteps(timeSteps)), _timeSteps(timeSteps)
{
}

const std::vector<double>& AsianOption::getTimeSteps() const
{
    return _timeSteps;
}

double AsianOption::payoffPath(const std::vector<double>& path) const
{
    if (path.size() != _timeSteps.size()) {
        throw std::invalid_argument("AsianOption::payoffPath: path size must match the number of time steps");
    }
    double sum = 0.0;
    for (std::size_t k = 0; k < path.size(); ++k) {
        sum += path[k];
    }
    double average = sum / path.size();
    return payoff(average);
}

bool AsianOption::isAsianOption() const
{
    return true;
}
