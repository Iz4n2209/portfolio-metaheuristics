#pragma once
#include "geneticalgorithm.h"

class AGG : public GeneticAlgorithm {
public:
    AGG(CrossType crosstype, int population_size, double pc, double pm);
    virtual ResultMH<double> optimize(Problem<double>& problem, int max_evals) override;
};