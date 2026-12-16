#pragma once

namespace xpt {

enum class WeightLimitState {
    unavailable,
    within,
    approaching,
    atOrOver
};

struct WeightLimitAssessment {
    WeightLimitState state = WeightLimitState::unavailable;
    double fill = 0;
    double margin = 0;
};

WeightLimitAssessment assessWeightLimit(double estimated, double limit);

enum class WeightBalancePageState {
    unsupportedAircraft,
    noFlightPlan,
    loadSheet
};

WeightBalancePageState weightBalancePageState(bool toliss, bool planLoaded);

} // namespace xpt
