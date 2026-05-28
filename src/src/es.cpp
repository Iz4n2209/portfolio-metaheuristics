#include "es.h"

ES::ES(double RATIO, double fi, double mu) : MH<double>(), RATIO(RATIO), fi(fi), mu(mu) {}

ResultMH<double> ES::optimize(Problem<double> &problem, int maxevals) {
    vector<double> s = problem.createSolution();
    double fitness_s = problem.fitness(s);
    ResultMH<double> result = optimizeFrom(s, fitness_s, problem, maxevals - 1);
    return ResultMH<double>(result.solution, result.fitness, result.evaluations + 1);
}

ResultMH<double> ES::optimizeFrom(vector<double>& s, double fitness_s, Problem<double> &problem, int maxevals) {
    int evals = 0;
    int m = problem.getSolutionSize();

    vector<double> best_solution = s;
    double best_fitness = fitness_s;

    double T = mu * abs(fitness_s) / -log(fi);
    double T_f = 1e-3;
    if (T_f >= T) T_f = T * 1e-3;

    int max_neighbors = 10 * m;
    int max_successes = m;

    double M = (double)(maxevals + 1) / max_neighbors;
    double beta = (T - T_f) / (M * T * T_f);

    pair<double, double> limits = problem.getSolutionDomainRange();

    vector<int> positions(m);
    iota(positions.begin(), positions.end(), 0);

    do {
        int n_successes = 0;
        int n_neighbors = 0;
        int random_idx = 0;
        Random::shuffle(positions);

        while (n_neighbors < max_neighbors && n_successes < max_successes && evals < maxevals) {
            if (random_idx == m) {
                random_idx = 0;
                Random::shuffle(positions);
            }

            int p1 = positions[random_idx++];
            int p2 = Random::get(0, m - 1);
            while (p2 == p1) p2 = Random::get(0, m - 1);

            if (s[p1] <= limits.first) continue;
            double intended_transfer  = RATIO * s[p1];
            double max_removable = min(intended_transfer, s[p1] - limits.first);
            double amount_to_transfer  = min(max_removable, limits.second - s[p2]);
            if ((s[p2] + amount_to_transfer < limits.first) || amount_to_transfer <= 0.0) continue;

            vector<double> prime_s = s;
            prime_s[p1] -= amount_to_transfer;
            prime_s[p2] += amount_to_transfer;

            double fitness_prime_s = problem.fitness(prime_s);
            double delta_f = fitness_s - fitness_prime_s;
            evals++;
            n_neighbors++;

            if (delta_f < 0.0 || Random::get(0.0, 1.0) < exp(-delta_f / T)) {
                s = prime_s;
                fitness_s = fitness_prime_s;
                n_successes++;

                if (fitness_s > best_fitness) {
                    best_solution = s;
                    best_fitness = fitness_s;
                }
            }
        }

        T = T / (1.0 + beta * T);

        if (n_successes == 0) break;

    } while (evals < maxevals);

    return ResultMH<double>(best_solution, best_fitness, evals);
}