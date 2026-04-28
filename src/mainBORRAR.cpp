#include <iostream>
#include <chrono>
#include <fstream>
#include <string>

#include "random.hpp"
#include "portfolioproblem.h"
#include "agg.h"
#include "age.h"
#include "am.h"

using namespace std;
using namespace chrono;

int main(int argc, char *argv[]) {

    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <fichero_params>" << endl;
        return 1;
    }

    string filename, filename_2025;
    double lo, hi;
    long int base_seed;
    int pop_size, max_evals;
    double pc, pm;

    ifstream cfg(argv[1]);
    if (!cfg.is_open()) { cerr << "No se pudo abrir: " << argv[1] << endl; return 1; }

    string key;
    while (cfg >> key) {
        if      (key == "filename")      cfg >> filename;
        else if (key == "filename_2025") cfg >> filename_2025;
        else if (key == "lo")            cfg >> lo;
        else if (key == "hi")            cfg >> hi;
        else if (key == "seed")          cfg >> base_seed;
        else if (key == "pop_size")      cfg >> pop_size;
        else if (key == "max_evals")     cfg >> max_evals;
        else if (key == "pc")            cfg >> pc;
        else if (key == "pm")            cfg >> pm;
    }
    cfg.close();

    PortfolioProblem train_prob(filename,      lo, hi);
    PortfolioProblem test_prob (filename_2025, lo, hi);
    Problem<double>* prob = dynamic_cast<Problem<double>*>(&train_prob);

    AGG agg_arit(CrossType::ARITHMETIC, pop_size, pc, pm);
    AGG agg_blx (CrossType::BLX,        pop_size, pc, pm);
    AGE age_arit(CrossType::ARITHMETIC, pop_size, pm);
    AGE age_blx (CrossType::BLX,        pop_size, pm);
    AM  am_all  (CrossType::BLX,        pop_size, pc, pm, AMType::ALL);
    AM  am_rand (CrossType::BLX,        pop_size, pc, pm, AMType::RAND);
    AM  am_best (CrossType::BLX,        pop_size, pc, pm, AMType::BEST);

    struct Config { string nombre; MH<double>* alg; };
    vector<Config> algoritmos = {
        {"AGG-Arit", &agg_arit},
        {"AGG-BLX",  &agg_blx},
        {"AGE-Arit", &age_arit},
        {"AGE-BLX",  &age_blx},
        {"AM-All",   &am_all},
        {"AM-Rand",  &am_rand},
        {"AM-Best",  &am_best}
    };

    const int NUM_RUNS = 50;

    cout << "\nFichero: " << filename << endl;
    cout << "pop_size=" << pop_size << "  pc=" << pc << "  pm=" << pm
         << "  max_evals=" << max_evals << "\n" << endl;

    cout << "Algoritmo\tFit15-24\tFit2025\t\tBenef2025\tEvals\t\tTiempo(s)" << endl;
    cout << string(90, '-') << endl;

    for (auto& cfg : algoritmos) {
        double sum_fit_train = 0, sum_fit_test = 0, sum_profit = 0,
               sum_evals = 0, sum_time = 0;

        for (int run = 0; run < NUM_RUNS; run++) {
            Random::seed(base_seed + run);

            auto t0 = high_resolution_clock::now();
            ResultMH<double> r = cfg.alg->optimize(*prob, max_evals);
            auto t1 = high_resolution_clock::now();

            sum_fit_train += r.fitness;
            sum_fit_test  += test_prob.fitness(r.solution);
            sum_profit    += test_prob.getProfit(r.solution);
            sum_evals     += r.evaluations;
            sum_time      += duration<double>(t1 - t0).count();
        }

        printf("%-12s\t%.3f\t\t%.3f\t\t%.3f\t\t%.1f\t\t%.3f\n",
            cfg.nombre.c_str(),
            sum_fit_train / NUM_RUNS,
            sum_fit_test  / NUM_RUNS,
            sum_profit    / NUM_RUNS,
            sum_evals     / NUM_RUNS,
            sum_time      / NUM_RUNS);
    }

    cout << string(90, '-') << endl;
    return 0;
}