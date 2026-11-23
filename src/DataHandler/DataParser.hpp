#ifndef DATAPARSER_HPP
#define DATAPARSER_HPP


#include <Eigen/Sparse>



using namespace Eigen;
using namespace std;



template <typename T = unsigned long long>
void loadCommutingMatrix(const string& matrixName,
                         const string& datasetName,
                         const string& directory,
                         SparseMatrix<T, RowMajor>& sparseMatrix);


template <typename T = unsigned long long>
vector<T> loadDeltas(const string& metaPath,
                     const string& datasetName,
                     const string& directory);



#endif // DATAPARSER_HPP
