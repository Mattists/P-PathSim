#ifndef HEADER_H
#define HEADER_H

#include <Eigen/Sparse>
#include <set>
#include <unordered_set>


using namespace Eigen;
using namespace std;



struct NaivePPStatistics {
    int exactCalculations = 0;
    int twoStepNeighborhoodPruned = 0;
};


template <typename T = unsigned long long>
set<pair<double, int>, greater<>> NaivePPTopK(SparseMatrix<T, RowMajor> &sparseMatrix,
                                              vector<T> &deltas,
                                              const SparseVector<T, RowMajor> &queryVector,
                                              T queryDelta,
                                              int k,
                                              NaivePPStatistics &statistics);


template <typename T = unsigned long long>
unordered_set<int> NaivePPRangeQuery(SparseMatrix<T, RowMajor> &sparseMatrix,
                                     vector<T> &deltas,
                                     const SparseVector<T, RowMajor> &queryVector,
                                     T queryDelta,
                                     double epsilon,
                                     NaivePPStatistics &statistics);



#endif //HEADER_H
