#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <chrono>
#include <fstream>
#include "problem.h"
#include "random.hpp"
#include "util.h"
#include "portfolioproblem.h"
#include "randomsearch.h"
#include "greedy.h"
#include "localsearch.h"
#include "agg.h"
#include "age.h"
#include "am.h"

using namespace std;
using namespace chrono;

struct AlgoritmoConfig {
    string nombre;
    MH<double>* algoritmo;
    int max_evaluaciones;
};

int main(int argc, char *argv[]) {
    string filename_2015_2024;
    string filename_2025;
    double lo;
    double hi;
    long int base_seed;
    int evals_greedy;
    int evals_random;
    int evals_ls;
    int pop_size;
    int max_evals;
    double pc;
    double pm;
    const int NUM_EJECUCIONES = 50;

    if (argc < 2) {
        cerr << "Uso: ejecutable <fichero_params>" << endl;
        return 1;
    }
    string params_filename = argv[1];

    ifstream params_file(params_filename);
    if (params_file.is_open()) {
        string key;
        while (params_file >> key) {
            if (key == "filename_2015_2024") params_file >> filename_2015_2024;
            else if (key == "filename_2025") params_file >> filename_2025;
            else if (key == "lo") params_file >> lo;
            else if (key == "hi") params_file >> hi;
            else if (key == "seed") params_file >> base_seed;
            else if (key == "evals_greedy") params_file >> evals_greedy;
            else if (key == "evals_random") params_file >> evals_random;
            else if (key == "evals_ls") params_file >> evals_ls;
            else if (key == "pop_size") params_file >> pop_size;
            else if (key == "max_evals") params_file >> max_evals;
            else if (key == "pc") params_file >> pc;
            else if (key == "pm") params_file >> pm;
        }
        params_file.close();
        cout << "\nConfiguracion cargada desde: " << params_filename << endl;
    } else cerr << "ADVERTENCIA: No se pudo abrir " << params_filename << endl;

    PortfolioProblem problema_2015_2024(filename_2015_2024, lo, hi);
    PortfolioProblem problema_2025(filename_2025, lo, hi);
    Problem<double> *problem_ptr = dynamic_cast<Problem<double>*>(&problema_2015_2024);

    GreedySearch greedyalg;
    RandomSearch<double> ralgalg;
    LocalSearch<double> lsalg;
    AGG agg_arit(CrossType::ARITHMETIC, pop_size, pc, pm);
    AGG agg_blx(CrossType::BLX, pop_size, pc, pm);
    AGE age_arit(CrossType::ARITHMETIC, pop_size, pm);
    AGE age_blx(CrossType::BLX, pop_size, pm);
    AM am_all(CrossType::BLX, pop_size, pc, pm, AMType::ALL);
    AM am_rand(CrossType::BLX, pop_size, pc, pm, AMType::RAND);
    AM am_best(CrossType::BLX, pop_size, pc, pm, AMType::BEST);

    vector<AlgoritmoConfig> algoritmos = {
        {"Greedy", &greedyalg, evals_greedy},
        {"RandomSearch", &ralgalg, evals_random},
        {"LocalSearch", &lsalg, evals_ls},
        {"AGG-Arit", &agg_arit, max_evals},
        {"AGG-BLX", &agg_blx, max_evals},
        {"AGE-Arit", &age_arit, max_evals},
        {"AGE-BLX", &age_blx, max_evals},
        {"AM-All", &am_all, max_evals},
        {"AM-Rand", &am_rand, max_evals},
        {"AM-Best", &am_best, max_evals}
    };

    cout << "\n2015-2024: " << filename_2015_2024 << endl;
    cout << "2025: " << filename_2025 << endl;
    cout << "Semilla base: " << base_seed << " | Rango: [" << lo << ", " << hi << "]\n\n" << endl;

    cout << "Algoritmo\tFitness 15-24\tFitness 25\tBeneficio 25\tEvaluaciones\tTiempo(s)" << endl;
    cout << string(90, '-') << endl;

    ofstream file_boxplot("resultados_boxplot.csv");
    if (file_boxplot.is_open()) file_boxplot << "alg,fitness\n";
    else cerr << "ADVERTENCIA: No se pudo crear resultados_boxplot.csv" << endl;

    for (size_t i = 0; i < algoritmos.size(); i++) {
        double sum_fitness_2015_2024 = 0.0;
        double sum_fitness_2025 = 0.0;
        double sum_beneficio_2025 = 0.0;
        double sum_evaluations = 0.0;
        duration<double> sum_time{0};

        for (int run = 0; run < NUM_EJECUCIONES; run++) {
            Random::seed(base_seed + run);

            auto t0 = high_resolution_clock::now();
            ResultMH<double> result = algoritmos[i].algoritmo->optimize(*problem_ptr, algoritmos[i].max_evaluaciones);
            auto t1 = high_resolution_clock::now();

            sum_time += t1 - t0;
            sum_fitness_2015_2024 += result.fitness;
            sum_evaluations += result.evaluations;
            sum_fitness_2025 += problema_2025.fitness(result.solution);
            sum_beneficio_2025 += problema_2025.getProfit(result.solution);

            if (file_boxplot.is_open()) file_boxplot << algoritmos[i].nombre << "," << result.fitness << "\n";
        }

        printf("%-15s\t%.3f\t\t%.3f\t\t%.3f\t\t%d\t\t%.3f\n",
               algoritmos[i].nombre.c_str(),
               sum_fitness_2015_2024 / NUM_EJECUCIONES,
               sum_fitness_2025 / NUM_EJECUCIONES,
               sum_beneficio_2025 / NUM_EJECUCIONES,
               (int)(sum_evaluations / NUM_EJECUCIONES),
               sum_time.count() / NUM_EJECUCIONES
            );
    }

    if (file_boxplot.is_open())
        file_boxplot.close();

    cout << string(90, '-') << endl;
    return 0;
}