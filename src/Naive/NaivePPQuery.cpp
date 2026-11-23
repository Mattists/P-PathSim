#include <Eigen/Sparse>
#include <unordered_set>
#include <set>

#include "NaivePPQuery.hpp"


using namespace std;
using namespace Eigen;


/**
 * Calculate the one step neighbor given a sparse matrix and a query object. This is essentially just all the columns
 * where the query object has non zero entries
 *
 * @param sparseMatrix the given sparse matrix
 * @param queryObject the index of our query object
 * @return a candidate list containing indices
 */
template <typename T = unsigned long long>
unordered_set<int> oneStepNeighbor(const SparseVector<T, RowMajor> &vector) {
    unordered_set<int> candidateList;
    for (typename SparseVector<T, RowMajor>::InnerIterator it(vector); it; ++it) {
        candidateList.insert((int) it.col());
    }
    return candidateList;
}


/**
 * Calculate the two step neighbor given a sparse matrix and a query object. This is essentially just all the objects
 * that have overlapping indices with our query object
 *
 * @param sparseMatrix the given sparse matrix
 * @param queryObject the index of our query object
 * @return a candidate list containing indices
 */
template <typename T = unsigned long long>
unordered_set<int> twoStepNeighbor(SparseMatrix<T, RowMajor> &sparseMatrix,
                                   const SparseVector<T, RowMajor> &queryVector) {
    unordered_set<int> candidateList;
    unordered_set<int> queryCols = oneStepNeighbor<T>(queryVector);
    for (int i = 0; i < sparseMatrix.rows(); i++) {
        for (auto col: queryCols) {
            if (sparseMatrix.coeff(i, col) != 0) {
                candidateList.insert(i);
                break;
            }
        }
    }
    return candidateList;
}


/**
 * Naive approach called 'naive++' in the paper.
 * It calculates the PathSim similarity only for for all two step neighbors.
 *
 * @param sparseMatrix
 * @param queryObject
 * @param k
 * @param statistics
 * @param diagonalValues
 * @return the k most similar objects to our query object  with their respective similarity
 */
template <typename T>
set<pair<double, int>, greater<>> NaivePPTopK(SparseMatrix<T, RowMajor> &sparseMatrix,
                                              vector<T> &deltas,
                                              const SparseVector<T, RowMajor> &queryVector,
                                              T queryDelta,
                                              int k,
                                              NaivePPStatistics &statistics) {

    set<pair<double, int>, greater<>> result;
    unordered_set<int> candidateList = twoStepNeighbor<T>(sparseMatrix, queryVector);

    for (auto const &candidate: candidateList) {
        double similarity = 2.0 * queryVector.dot(sparseMatrix.row(candidate)) / (queryDelta + deltas[candidate]);
        result.insert(make_pair(similarity, candidate));
        if (result.size() > k) {
            result.erase(*result.rbegin());
        }
        statistics.exactCalculations++;
    }

    statistics.twoStepNeighborhoodPruned = (int) (sparseMatrix.rows() - candidateList.size());
    return result;
}


/**
 * Naive approach called 'naive++' in the paper.
 * It calculates the PathSim similarity only for for all two step neighbors.
 *
 * @param sparseMatrix the sparse matrix we will operate on
 * @param queryObject the given query object
 * @param epsilonThreshold epsilon threshold for the PathSim score e.g. 0.6 for all object with a similarity of more then 0.6
 * @param diagonalValues the diagonal values that were previously calculated
 * @return all objects that have a similarity to our query object of at least epsilonThreshold
 */
template <typename T>
unordered_set<int> NaivePPRangeQuery(SparseMatrix<T, RowMajor> &sparseMatrix,
                                     vector<T> &deltas,
                                     const SparseVector<T, RowMajor> &queryVector,
                                     T queryDelta,
                                     double epsilon,
                                     NaivePPStatistics &statistics) {

    unordered_set<int> result;
    unordered_set<int> candidateList = twoStepNeighbor<T>(sparseMatrix, queryVector);

    for (auto const &candidate: candidateList) {
        double similarity = 2.0 * queryVector.dot(sparseMatrix.row(candidate)) / (queryDelta + deltas[candidate]);
        if (similarity >= epsilon) {
            result.insert(candidate);
        }
        statistics.exactCalculations++;
    }

    statistics.twoStepNeighborhoodPruned = (int) (sparseMatrix.rows() - candidateList.size());
    return result;
}



// ----------------------------------- Instantiation of template functions --------------------------


template unordered_set<int> oneStepNeighbor(const SparseVector<unsigned long long, 
                                            RowMajor> &);


template unordered_set<int> oneStepNeighbor(const SparseVector<long double, 
                                            RowMajor> &);


template unordered_set<int> twoStepNeighbor(SparseMatrix<unsigned long long, RowMajor> &, 
                                            const SparseVector<unsigned long long, 
                                            RowMajor> &);


template unordered_set<int> twoStepNeighbor(SparseMatrix<long double, RowMajor> &, 
                                            const SparseVector<long double, 
                                            RowMajor> &);


template set<pair<double, int>, greater<>> NaivePPTopK<unsigned long long>(SparseMatrix<unsigned long long, RowMajor> &, 
                                                                           vector<unsigned long long> &, 
                                                                           const SparseVector<unsigned long long, RowMajor> &, 
                                                                           unsigned long long, 
                                                                           int, 
                                                                           NaivePPStatistics&);


template set<pair<double, int>, greater<>> NaivePPTopK<long double>(SparseMatrix<long double, RowMajor> &, 
                                                                    vector<long double> &, 
                                                                    const SparseVector<long double, RowMajor> &, 
                                                                    long double, 
                                                                    int, 
                                                                    NaivePPStatistics&);


template unordered_set<int> NaivePPRangeQuery<unsigned long long>(SparseMatrix<unsigned long long, RowMajor> &, 
                                                                  vector<unsigned long long> &, 
                                                                  const SparseVector<unsigned long long, RowMajor> &, 
                                                                  unsigned long long, 
                                                                  double, 
                                                                  NaivePPStatistics&);


template unordered_set<int> NaivePPRangeQuery<long double>(SparseMatrix<long double, RowMajor> &, 
                                                           vector<long double> &, 
                                                           const SparseVector<long double, RowMajor> &, 
                                                           long double, 
                                                           double, 
                                                           NaivePPStatistics&);
