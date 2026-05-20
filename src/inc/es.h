#pragma once
#include <mh.h>
#include <portfolioproblem.h>

class ES : public MH<double> {
    private:
        double T_f = 1e-3;
        double fi;
        double mu;
    public:
        ES(double fi=0.3, double mu=0.2);
        virtual ResultMH<double> optimize(Problem<double>& problem, int maxevals) override;
        ResultMH<double> optimizeFrom(vector<double>& s, double fitness_s, Problem<double>& problem, int maxevals);
};