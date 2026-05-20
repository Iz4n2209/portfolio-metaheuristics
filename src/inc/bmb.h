#pragma once
#include <mh.h>
#include "localsearch.h"
#include <portfolioproblem.h>

class BMB : public MH<double> {
    private:
        LocalSearch<double> ls;
        int n_iters;
    public:
        BMB(int n_iters = 5);
        virtual ResultMH<double> optimize(Problem<double>& problem, int maxevals) override;
};