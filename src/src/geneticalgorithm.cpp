#include "geneticalgorithm.h"

using namespace std;

GeneticAlgorithm::GeneticAlgorithm(CrossType crossover, int pop_size, double pc, double pm) {
    this->crossover_type = crossover;
    this->population_size = pop_size;
    this->pc = pc;
    this->pm = pm;
}

int GeneticAlgorithm::tournament(const vector<double>& fitnesses, int k) {
    int best = Random::get(0, (int)fitnesses.size() - 1);
    for (int i = 1; i < k; i++) {
        int candidate = Random::get(0, (int) fitnesses.size() - 1);
        if (fitnesses[candidate] > fitnesses[best])
            best = candidate;
    }

    return best;
}

void GeneticAlgorithm::mutate(vector<double>& individual) {
    const double RATIO = 0.15;
    int n = individual.size();
    
    int random_gene_1 = Random::get(0, n - 1);
    int random_gene_2 = Random::get(0, n - 1);
    while (random_gene_2 == random_gene_1) // Para comparaciones como esta tal vez sea necesario recurrir a la tolerancia
        random_gene_2 = Random::get(0, n - 1);

    double transfer = RATIO * individual[random_gene_1];
    individual[random_gene_1] -= transfer;
    individual[random_gene_2] += transfer;

    // Hay que comprobar que no se han violado las restricciones
}

pair<vector<double>, vector<double>> GeneticAlgorithm::crossArithmetic(const vector<double>& f1, const vector<double>& f2) {
    int n = f1.size();
    vector<double> h1(n), h2(n);
    for (int i = 0; i < f1.size(); i++) {
        if (f1[i] != f2[i]) {   // Para comparaciones como esta tal vez sea necesario recurrir a la tolerancia
            double sigma = Random::get(0.0, 1.0);
            h1[i] = sigma * f1[i] + (1 - sigma) * f2[i];
            h2[i] = (1 - sigma) * f1[i] + sigma * f2[i];
        } else
            h1[i] = h2[i] = f1[i];
    }

    // Hay que comprobar que no se han violado las restricciones
    return {h1, h2};
}

pair<vector<double>, vector<double>> GeneticAlgorithm::crossBLX(const vector<double>& f1, const vector<double>& f2, double alpha) {
        int n = f1.size();
        vector<double> h1(n), h2(n);

        for (int i = 0; i < n; i++) {
            if (f1[i] != f2[i]) {   // Para comparaciones como esta tal vez sea necesario recurrir a la tolerancia
                double hmin = min(f1[i], f2[i]);
                double hmax = max(f1[i], f2[i]);
                double I = abs(hmax - hmin);
                double lo = hmin - alpha * I;
                double hi = hmax + alpha * I;

                h1[i] = Random::get(lo, hi);
                h2[i] = Random::get(lo, hi);
            } else 
                h1[i] = h2[i] = f1[i];
        }

        // Hay que comprobar que no se han violado las restricciones
        return {h1, h2};
}

int GeneticAlgorithm::bestIndex(const vector<double>& fitnesses) {
    int best = 0;
    for (int i = 1; i < (int)fitnesses.size(); i++)
        if (fitnesses[i] > fitnesses[best]) best = i;
    return best;
}

int GeneticAlgorithm::worstIndex(const vector<double>& fitnesses) {
    int worst = 0;
    for (int i = 1; i < (int)fitnesses.size(); i++)
        if (fitnesses[i] < fitnesses[worst]) worst = i;
    return worst;
}





