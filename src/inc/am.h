#pragma once
#include "agg.h"
#include "localsearch.h"

enum class AMType {ALL, RAND, BEST};

class AM : public AGG {
private:
    LocalSearch<double> ls;
    AMType type;
    void applyLS(int idx, Problem<double>& problem, int max_evals, unsigned int& evals, vector<vector<double>>& population, vector<double>& population_fitnesses, vector<double>& best_solution, double& best_fitness);

public:
    AM(CrossType crossover, int population_size, double pc, double pm, AMType type);
    virtual ResultMH<double> optimize(Problem<double>& problem, int max_evals) override;
};