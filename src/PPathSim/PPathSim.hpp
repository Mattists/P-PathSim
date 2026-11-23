#ifndef PPATHSIM_HPP
#define PPATHSIM_HPP

#include <Eigen/Sparse>
#include <set>
#include "PPathSimHelper.hpp"
#include "../RTree/RTree.h"

using namespace Eigen;
using namespace std;

template <typename T = unsigned long long>
SparseMatrix<T, RowMajor> loadPPathSimRangeQueryMatrixExtend(const string& directory,
                                                             const string& datasetName,
                                                             const string& matrixName,
                                                             const string& attributeFileName,
                                                             const double upperBound,
                                                             const double lowerBound = 0.0,
                                                             const bool weighted = false,
                                                             const char delimiter = ',',
                                                             const bool nameByEdgeType = false,
                                                             const bool shortDeltaName = false);

#endif //PPATHSIM_HPP