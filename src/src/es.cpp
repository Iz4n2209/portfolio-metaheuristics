#include "es.h"

ES::ES(double fi, double mu) : MH<double>(), fi(fi), mu(mu) {}

static const double RATIO = 0.4;

ResultMH<double> ES::optimize(Problem<double> &problem, int maxevals) {
    vector<double> s = problem.createSolution();
    double fitness_s = problem.fitness(s);
    return optimizeFrom(s, fitness_s, problem, maxevals - 1);
}

ResultMH<double> ES::optimizeFrom(vector<double>& s, double fitness_s, Problem<double> &problem, int maxevals) {
    int evals = 0;
    int m = problem.getSolutionSize();

    vector<double> best_solution = s;
    double best_fitness = fitness_s;

    double T = mu * abs(fitness_s) / -log(fi);
    double T_f_local = 1e-3;
    if (T_f_local >= T) T_f_local = T * 1e-3;

    int max_neighbors = 10 * m;
    int max_successes = m;

    double M = (double)(maxevals + 1) / max_neighbors;
    double beta = (T - T_f_local) / (M * T * T_f_local);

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

            // Mismo operador que BL: transferencia de RATIO*w[p1] hacia p2
            if (s[p1] <= limits.first) continue;
            double intended  = RATIO * s[p1];
            double removable = min(intended, s[p1] - limits.first);
            double transfer  = min(removable, limits.second - s[p2]);
            if ((s[p2] < limits.first && transfer < limits.first) || transfer <= 0.0) continue;

            vector<double> prime_s = s;
            prime_s[p1] -= transfer;
            prime_s[p2] += transfer;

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