#pragma once
#include "ils.h"
#include <localsearch.h>

class ILS_BL : public ILS {
private:
    LocalSearch<double> ls;
protected:
    ResultMH<double> localSearch(vector<double>& s, double fitness_s, Problem<double>& problem, int maxevals) override;
public:
    ILS_BL(int n_iters = 5);
};