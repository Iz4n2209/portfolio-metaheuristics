#include "bmb.h"
#include <limits>

BMB::BMB(int n_iters) : MH<double>(), ls(0.4), n_iters(n_iters) {}

ResultMH<double> BMB::optimize(Problem<double>& problem, int maxevals) {
    int evals = 0;
    int evals_per_iters = maxevals / n_iters;

    double best_fitness = numeric_limits<double>::lowest();
    vector<double> best_solution;

    for(int i = 0; i < n_iters; i++) {
        vector<double> s = problem.createSolution();
        double fitness_s = problem.fitness(s);
        evals++;

        ResultMH<double> result = ls.optimizeFrom(s, fitness_s, problem, evals_per_iters - 1);
        evals += result.evaluations;

        if (result.fitness > best_fitness) {
            best_solution = result.solution;
            best_fitness = result.fitness;
        }
        
    }

    return ResultMH<double>(best_solution, best_fitness, evals);
}