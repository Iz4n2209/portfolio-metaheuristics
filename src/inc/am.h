#pragma once
#include "agg.h"
#include "localsearch.h"

enum class AMType {ALL, RAND, BEST};

class AM : public AGG {
private:
    LocalSearch<double> ls;
    AMType type;

public:
    AM(CrossType crossover, int population_size, double pc, double pm, AMType type);
    virtual ResultMH<double> optimize(Problem<double>& problem, int max_evals) override;
};