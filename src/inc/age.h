#pragma once
#include <mh.h>
#include <portfolioproblem.h>
#include "geneticalgorithm.h"

class AGE : public GeneticAlgorithm {
public:
    AGE(CrossType crossover, int population_size, double pm);
    ResultMH<double> optimize(Problem<double>& problem, int max_evals) override;
};