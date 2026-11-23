#include <Eigen/Sparse>
#include <string>
#include <iostream>
#include <fstream>
#include <unsupported/Eigen/SparseExtra>
#include <filesystem>

#include "DataParser.hpp"
#include "utils.hpp"



namespace fs = std::filesystem;
using namespace Eigen;
using namespace std;



template <typename T>
void loadCommutingMatrix(const string& matrixName,
                         const string& datasetName,
                         const string& directory,
                         SparseMatrix<T, RowMajor>& sparseMatrix) {

    fs::path datasetPath = fs::path(directory) / datasetName;
    fs::path matrixDirPath = datasetPath / "matrices";
    fs::path matrixPath = matrixDirPath / (matrixName + ".mtx");
    ifstream matrixFile(matrixPath);
    if (!matrixFile.is_open()) throw runtime_error("Can not open commuting matrix file: " + matrixPath.string());
    matrixFile.close();
    loadMarket(sparseMatrix, matrixPath);
}



template <typename T>
vector<T> loadDeltas(const string& metaPath,
                     const string& datasetName,
                     const string& directory) {

    fs::path diag_path = fs::path(directory) / datasetName / "matrices" / (metaPath + ".delta");
    ifstream csvFile(diag_path);
    if (!csvFile.is_open()) throw runtime_error("Could not open delta file for matrix " + metaPath + " in dataset "
                                                + datasetName + " at " + diag_path.string() + ". " +
                                                "Did you use the short option when creating the delta file? " + 
                                                "If so only use the first half of metaPath (e.g., APV for APVPA) as input.");
    string line;
    getline(csvFile, line);
    vector<T> result = deserialize<T>(line);
    csvFile.close();
    return result;
}



// ----------------------------------- Instantiation of template functions --------------------------


template void loadCommutingMatrix<unsigned long long>(const string&,
                                                      const string&,
                                                      const string&,
                                                      SparseMatrix<unsigned long long, RowMajor>&);


template void loadCommutingMatrix<long double>(const string&,
                                                      const string&,
                                                      const string&,
                                                      SparseMatrix<long double, RowMajor>&);


template vector<unsigned long long> loadDeltas<unsigned long long>(const string&,
                                                                   const string&,
                                                                   const string&);
                                                                   

template vector<long double> loadDeltas<long double>(const string&,
                                                     const string&,
                                                     const string&);
