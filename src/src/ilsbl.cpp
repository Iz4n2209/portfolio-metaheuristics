#include "ilsbl.h"

ILS_BL::ILS_BL(int n_iters) : ILS(n_iters), ls(0.4) {}

ResultMH<double> ILS_BL::localSearch(vector<double>& s, double fitness_s, Problem<double>& problem, int maxevals) {
    return ls.optimizeFrom(s, fitness_s, problem, maxevals);
}