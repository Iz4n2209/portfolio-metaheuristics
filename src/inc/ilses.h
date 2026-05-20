#pragma once
#include "ils.h"
#include <es.h>

class ILS_ES : public ILS {
private:
    ES es;
protected:
    ResultMH<double> localSearch(vector<double>& s, double fitness_s, Problem<double>& problem, int maxevals) override;
public:
    ILS_ES(int n_iters = 5);
};