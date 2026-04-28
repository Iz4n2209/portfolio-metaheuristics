#pragma once
#include <mh.h>
#include <vector>

using namespace std;

template <typename tDomain>
class LocalSearch : public MH<tDomain> {
private:
    const double RATIO = 0.4;

    vector<pair<int,int>> generateNeighborhood(int N);
public:
    LocalSearch() : MH<tDomain>() {}
    virtual ~LocalSearch() {}

    virtual ResultMH<tDomain> optimize(Problem<tDomain> &problem, int maxevals) override;
};
