#include <iostream>
#include <fstream>
#include <cmath>
#include <unsupported/Eigen/SparseExtra>
#include <thread>
#include <numeric>
#include <filesystem>
#include <Eigen/Sparse>
#include <string>
#include "PPathSim.hpp"
#include "PPathSimHelper.hpp"
#include "../RTree/RTree.h"
#include "../DataHandler/DataParser.hpp"
#include "../DataHandler/Preprocessor.hpp"
#include "../DataHandler/utils.hpp"

namespace fs = filesystem;
using namespace Eigen;
using namespace std;
using std::chrono::high_resolution_clock;
using std::chrono::time_point;
using std::chrono::duration_cast;
using std::chrono::duration;
using std::chrono::milliseconds;
using std::chrono::seconds;


/**
 *
 * Instantiation of template function for the usage of unweighted edges leading to unsigned long long values in the commuting matrix.
 * The meta path is created using a range query for the PPathSim approach by extending an existing matrix by multiplication with a quadratic proximity matrix.
 * Note that only the (last) proximity matrix is created using this function. The previous part of the resulting meta path is assumed to be already present (by preprocessing).
 * Further note that the more general case where the proximity-based virtual edge is in the middle of the meta path is considered here as this meta path can
 * simply be split up into two parts where the left part up to the virtual edge is considered here. The returned matrix is then multiplied with the right part
 * to retrieve the full commuting matrix needed for PathSim computation.
 *
 * @param directory The directory where the data is stored.
 * @param datasetName The name of the dataset.
 * @param matrixName The name of the matrix/meta path to create. It is assumed that the left part of the matrix or its inverse is present.
 *                   If the inverse is present, the left matrix is denoted leftMatrix^-1 for a single adjacency matrix and (leftMatrix)^-1
 *                   for a more complex commuting matrix when edges types are used for naming, otherwise the name is simplay inverted.
 * @param attributeFileName The name of the file containing the attributes used to perform the proximity computation.
 * @param upperBound The range around the queryObject in that points will be considered as neighbors, i.e. the epsilon range.
 * @param lowerBound The minimum range around the queryObject that has to be reached to consider points as neighbors, default value is 0.
 * @param weighted Boolean that indicates whether the edges are weighted or not weighted.
 * @param delimiter The delimiter used to separate the attributes in the file containing the attributes.
 * @param nameByEdgeType Boolean that indicates whether the edges types are used for naming the matrices.
 * @param shortDeltaName Boolean that indicates whether the short name (only first half of round-trip meta path) should be used to name the
 *                       delta file. This might be necessary as there is a limit on the length of the file name in some file systems.
 * @return The commuting matrix for the meta path created using the PPathSim approach.
 */
template <>
SparseMatrix<unsigned long long, RowMajor> loadPPathSimRangeQueryMatrixExtend(const string& directory,
                                                                              const string& datasetName,
                                                                              const string& matrixName,
                                                                              const string& attributeFileName,
                                                                              const double upperBound,
                                                                              const double lowerBound,
                                                                              const bool weighted,
                                                                              const char delimiter,
                                                                              const bool nameByEdgeType,
                                                                              const bool shortDeltaName) {

    // time_point<high_resolution_clock> t1, t2, t3, t4;                                                                            

    if (!weighted) {
        PathManager pm("RangeQuery", matrixName, directory, datasetName, attributeFileName, to_string(lowerBound) + '_' + to_string(upperBound));

        SparseMatrix<unsigned long long, RowMajor> existingMatrix;
        if (loadMatrix(pm.getMatrixPath(), existingMatrix)) {
            return existingMatrix;
        } 
        SparseMatrix<unsigned long long, RowMajor> leftMatrix = loadLeftMatrix(directory, datasetName, matrixName, pm.getMatrixDirPath(), nameByEdgeType);
        SparseMatrix<unsigned long long, RowMajor> rightMatrix(leftMatrix.cols(), leftMatrix.cols());

        ifstream attributeFileStream(pm.getAttributeFilePath());
        if (!attributeFileStream.is_open())
            throw runtime_error("Could not open file " + pm.getAttributeFilePath().string());
        
        Tree RTree = CreateRTree(directory, datasetName, attributeFileName, delimiter);

        // t1 = high_resolution_clock::now();
        string line;
        int lineCount = 0;
        while (getline(attributeFileStream, line)) {
            int id;
            double coords[DIMENSIONALITY];
            
            if (processLine(id, coords, line, lineCount, delimiter)) {
                // t3 = high_resolution_clock::now();
                set<pair<double, int>, less<>>neighbors = RTree.RangeQuery(coords, coords, lowerBound, upperBound, MySearchCallback);
                // t4 = high_resolution_clock::now();
                // auto duration1 = duration_cast<milliseconds>(t4 - t3).count();
                // cout << "Single RangeQuery performed in " << duration1 << "ms." << endl;

                SparseVector<unsigned long long, RowMajor> sparseVector(leftMatrix.cols());
                for (const pair<double, int> &neighbor: neighbors) {
                    sparseVector.coeffRef(neighbor.second) = 1u;
                }
                rightMatrix.row(id) = sparseVector;
            }
            lineCount++;
        }
        // t2 = high_resolution_clock::now();
        // auto duration = duration_cast<milliseconds>(t2 - t1).count();
        // cout << "Creating rightMatrix in " << duration << "ms using " << lineCount << " iterations." << endl;  

        SparseMatrix<unsigned long long, RowMajor> sparseMatrix = leftMatrix * rightMatrix;

        saveMarket(sparseMatrix, pm.getMatrixPath());

        createAndStoreDeltas(sparseMatrix, matrixName, pm.getMatrixDirPath(), nameByEdgeType, pm.getNameAdd(), shortDeltaName);

        return sparseMatrix;

    } else {

        cerr << "Error: Invalid usage of the function with weighted = true" << endl;
        return SparseMatrix<unsigned long long, RowMajor>();
    }
}
