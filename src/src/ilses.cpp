#include "ilses.h"

ILS_ES::ILS_ES(int n_iters) : ILS(n_iters), es() {}

ResultMH<double> ILS_ES::localSearch(vector<double>& s, double fitness_s, Problem<double>& problem, int maxevals) {
    return es.optimizeFrom(s, fitness_s, problem, maxevals);
}
