#ifndef PREPROCESSOR_HPP
#define PREPROCESSOR_HPP

#include <Eigen/Sparse>



using namespace Eigen;
using namespace std;



template <typename T = unsigned long long>
void preprocessDataset(const string& datasetName,
                       const string& directory,
                       bool nameByEdgeType=false);


template <typename T = unsigned long long>
void createAndStoreDeltas(SparseMatrix<T, RowMajor> sparseMatrix,
                          const string& matrixName,
                          const string& directory,
                          bool nameByEdgeType = false,
                          const string& matrixNameAddition = "",
                          const bool shortName = false);


template <typename T = unsigned long long>
void generatePartialCommutingMatrix(const string& datasetName,
                                    const string& directory,
                                    const string& metaPath,
                                    bool nameByEdgeType = false);


template <typename T = unsigned long long>
void generatePartialCommutingMatrix(const string& datasetName,
                                    const string& directory,
                                    const vector<string>& metaPaths,
                                    bool nameByEdgeType = false);


#endif //PREPROCESSOR_HPP
