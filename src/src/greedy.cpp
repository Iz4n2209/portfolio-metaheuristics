#include <greedy.h>

vector<double> GreedySearch::createGreedySolution(const vector<double> &heuristics, double lo, double hi, int n) {
    vector<double> solution(n, 0.0);

    vector<pair<double, int>> companies;
    for (int i = 0; i < n; i++)
        companies.push_back({heuristics[i], i});
    
    sort(companies.rbegin(), companies.rend());
    const double TOLERANCE = 1e-8;

    double diff = 1.0;
    for (int i = 0; i < n && diff > TOLERANCE; i++) {
        double add = min(hi, diff);
        solution[companies[i].second] = add;
        diff -= add;
    }

    return solution;
}

ResultMH<double> GreedySearch::optimize(Problem<double> &problem, int maxevals) {
    PortfolioProblem &pp = dynamic_cast<PortfolioProblem &>(problem); // <<Dynamic cast>> necesario para usar métodos de la clase <<portfoliproblem>>
 
    int n = pp.getSolutionSize();
    pair<double, double> limits = pp.getSolutionDomainRange();
 
    vector<double> heuristics = pp.getHeuristics();
    vector<double> solution = createGreedySolution(heuristics, limits.first, limits.second, n);
 
    tFitness fit = pp.fitness(solution);
 
    return ResultMH<double>(solution, fit, 1);
}
