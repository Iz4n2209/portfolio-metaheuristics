#pragma once
#include <mh.h>
#include <portfolioproblem.h>

class ILS : public MH<double> {
protected:
    int n_iters;
    double population_percentage;

    vector<double> mutate(vector<double> s, Problem<double>& problem);
    virtual ResultMH<double> localSearch(vector<double>& s, double fitness_s, Problem<double>& problem, int maxevals) = 0;
public:
    ILS(int n_iters = 5, double population_percentage = 0.2);
    virtual ResultMH<double> optimize(Problem<double>& problem, int maxevals) override;
};