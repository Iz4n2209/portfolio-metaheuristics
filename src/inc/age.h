#pragma once
#include "geneticalgorithm.h"

class AGE : public GeneticAlgorithm {
public:
    AGE(CrossType crossover, int population_size, double pm);
    virtual ResultMH<double> optimize(Problem<double>& problem, int max_evals) override;
};