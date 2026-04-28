#pragma once
#include <mh.h>
#include <portfolioproblem.h>
#include "geneticalgorithm.h"

class AGG : public GeneticAlgorithm {
public:
    AGG(CrossType crosstype, int population_size, double pc, double pm);
    ResultMH<double> optimize(Problem<double>& problem, int max_evals) override;
};