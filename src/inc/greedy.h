#pragma once
#include <mh.h>
#include <portfolioproblem.h>

using namespace std;

class GreedySearch : public MH<double> {
public:
    GreedySearch() : MH<double>() {}
    virtual ~GreedySearch() {}

    virtual ResultMH<double> optimize(Problem<double> &problem, int maxevals) override;
    vector<double> createGreedySolution(const vector<double> &heuristics, double lo, double hi, int n);
};
