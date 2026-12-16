#include "weight_balance.h"

#include <algorithm>
#include <cmath>

namespace xpt {

WeightLimitAssessment assessWeightLimit(double estimated, double limit) {
    WeightLimitAssessment result;
    if (!std::isfinite(estimated) || !std::isfinite(limit) || estimated <= 0 || limit <= 0) return result;

    result.fill = std::min(1.0, estimated / limit);
    result.margin = limit - estimated;
    result.state = estimated >= limit ? WeightLimitState::atOrOver
                  : result.fill >= 0.95 ? WeightLimitState::approaching
                                        : WeightLimitState::within;
    return result;
}

WeightBalancePageState weightBalancePageState(bool toliss, bool planLoaded) {
    if (!toliss) return WeightBalancePageState::unsupportedAircraft;
    return planLoaded ? WeightBalancePageState::loadSheet : WeightBalancePageState::noFlightPlan;
}

} // namespace xpt
