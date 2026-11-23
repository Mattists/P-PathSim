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
#include "../DataHandler/DataParser.hpp"
#include "../DataHandler/Preprocessor.hpp"
#include "../DataHandler/utils.hpp"
#include "../RTree/RTree.h"

namespace fs = filesystem;
using namespace Eigen;
using namespace std;

/**
 * Create an instance of the class that holds the path and matrix names used to store the matrices created by the PPathSim approach.
 * @param queryType The query type, i.e. "RangeQuery" or "TopKQuery"
 * @param matrixName The name of the matrix/meta path, e.g. PELLLEP.
 * @param directory The directory where the data is stored.
 * @param datasetName The name of the dataset.
 * @param attributeFileName The name of the file containing the attributes used to perform the proximity computation
 * @param paramStr A string containing the parameters, i.e. the k-value for a top-k query and "minRange_maxRange" for a range query.
 */
PathManager::PathManager(const std::string& queryType, 
                         const std::string& matrixName, 
                         const std::string& directory, 
                         const std::string& datasetName,
                         const std::string& attributeFileName, 
                         const std::string& paramStr) {
    nameAdd = queryType + paramStr;
    name = matrixName + nameAdd;
    datasetPath = fs::path(directory) / datasetName;
    matrixDirPath = datasetPath / "matrices";
    matrixPath = matrixDirPath / (name + ".mtx");
    attributeFilePath = datasetPath / attributeFileName;
}

std::string PathManager::getNameAdd() const {
    return nameAdd;
}

std::string PathManager::getName() const {
    return name;
}

fs::path PathManager::getDatasetPath() const {
    return datasetPath;
}

fs::path PathManager::getMatrixDirPath() const {
    return matrixDirPath;
}

fs::path PathManager::getMatrixPath() const {
    return matrixPath;
}

fs::path PathManager::getAttributeFilePath() const {
    return attributeFilePath;
}


/**
 *
 * This function creates and initializes an R-tree for DIMENSIONALITY-dimensional data.
 * The file containing the data is assumed to hold the objects ID as first column
 * followed by the DIMENSIONALITY-dimensional data values in the respective number of columns.
 *
 * @param directory The directory where the data is stored.
 * @param datasetName The name of the dataset.
 * @param attributeFileName The name of the file containing the attributes used to create the RTree.
 * @param delimiter The delimiter used to separate the attributes in the file containing the attributes.
 * @return The R-tree.
 */
Tree
CreateRTree(const string& directory,
            const string& datasetName,
            const string& attributeFileName,
            const char delimiter) {

    fs::path datasetPath = fs::path(directory) / datasetName;
    fs::path attributeFilePath = datasetPath / attributeFileName;
    ifstream attributeFileStream(attributeFilePath);

    if (!attributeFileStream.is_open()) throw runtime_error("Could not open file "+ attributeFilePath.string());

    Tree RTree;
    string line;
    int lineCount = 0;
    while (getline(attributeFileStream, line)) {
        // Entry contains: id, DIMENSIONALITY * values
        vector<string> entry = split(line, delimiter);

        if (entry.size() != DIMENSIONALITY + 1) {
            throw std::invalid_argument("Line " + std::to_string(lineCount) + " does not have exactly " + std::to_string(DIMENSIONALITY) + " entries after the ID column.");
        }
    

        try {
            int id = stoi(entry[0]);

            // Declare an array with size DIMENSIONALITY
            double coords[DIMENSIONALITY]; 

            // Loop over all dimensions and convert the values directly into the array
            for (size_t x = 0; x < DIMENSIONALITY; ++x) {
                coords[x] = stod(entry[x + 1]);  // entry[0] is the ID, so we start from entry[1] 
            }

            // Insert point at position -> min = max for points (different min and max values are needed to represent rectangles)
            RTree.Insert(coords, coords, id); // Use the array directly for insertion
        } catch (const invalid_argument& e) {
            cout << "Warning: Error occurred while converting values to double. Skipping line " << entry[0] << endl;
        } catch (const out_of_range& e) {
            cout << "Warning: Index out of range for entry. Skipping line " << entry[0] << endl;
        } catch (const exception& e) {
            cout << "Warning: An unexpected error occurred: " << e.what() << ". Skipping line " << entry[0] << endl;
        }
        lineCount++;
    }
    return RTree;
}


/**
 *
 * This function is used when querying the RTree.
 * Adapt it to handle each processed data point, e.g. print its id.
 *
 * @return True.
 */
bool MySearchCallback(int id)
{
    //cout << id << endl;
    return true;
}


/**
 *
 * Function to process a line read from a file. The line is parsed into a variable for the id and an array for the attributes.
 *
 * @param id Variable to store the id of the processed line.
 * @param coords Array to store the attribute values of the processed line.
 * @param line The actual line to process.
 * @param lineCount The index of the line to output in potential errors or warnings.
 * @param delimiter The delimiter used to separate the attributes in the line.
 * @return A Boolean indicating whether the line has been parsed successfully.
 */
bool processLine(int& id, 
                 double coords[DIMENSIONALITY],
                 const string line,
                 const int lineCount,
                 const char delimiter) {
    // Entry contains: id, DIMENSIONALITY * values
    vector<string> entry = split(line, delimiter);

    if (entry.size() != DIMENSIONALITY + 1) {
        cout << "Error: Line " << lineCount << " does not have exactly " << DIMENSIONALITY << " entries after the ID column." << endl;
        return false;
    }

    for (size_t x = 1; x <= DIMENSIONALITY; ++x) {
        if (entry[x].empty()) {
            cout << "Warning: Skipping line " << lineCount << " due to empty values." << endl;
            return false;
        }
    }

    try {
        id = stoi(entry[0]);

        // Loop over all dimensions and convert the values directly into the array
        for (size_t x = 0; x < DIMENSIONALITY; ++x) {
            coords[x] = stod(entry[x + 1]); // entry[0] is the ID, so we start from entry[1]
        }
        return true;
    } catch (const invalid_argument& e) {
        cout << "Warning: Error occurred while converting values to double. Skipping line " << entry[0] << endl;
        return false;
    } catch (const out_of_range& e) {
        cout << "Warning: Index out of range for entry. Skipping line " << entry[0] << endl;
        return false;
    } catch (const exception& e) {
        cout << "Warning: An unexpected error occurred: " << e.what() << ". Skipping line " << entry[0] << endl;
        return false;
    }    
}


/**
 *
 * Function to create and load an adjacency matrix if existent.
 *
 * @param matrixPath The path leading to the matrix file (if it exists).
 * @param sparseMatrix Variable to store the matrix.
 * @return A Boolean indicating whether the matrix was loaded successfully.
 */
template <typename T>
bool loadMatrix(const fs::path matrixPath, 
                SparseMatrix<T, RowMajor>& sparseMatrix) {
    ifstream matrixStream(matrixPath);
    if (matrixStream.is_open()) {
        matrixStream.close();
        loadMarket(sparseMatrix, matrixPath);
        return true;
    }
    return false;
}


/**
 *
 * Function to create and load the left of the commuting matrices required to create a new P-PathSim meta path, i.e. the matrix containing all edges except for the last one.
 * The last matrix is the one based on the feature-based proximity computation.
 * The left matrix is always assumed to be present and is not changed by the PPathSim approach, while the right matrix has to be created or updated depending on the approach.
 *
 * @param directory The directory where the data is stored.
 * @param datasetName The name of the dataset.
 * @param matrixName The name of the matrix/meta path.
 * @param matrixDirPath The path where the matrix file is stored.
 * @param nameByEdgeType Boolean that indicates whether the edges types are used for naming the matrices.
 * @return The matrix.
 */
SparseMatrix<unsigned long long, RowMajor> loadLeftMatrix(const string& directory, 
                                                          const string& datasetName, 
                                                          const string& matrixName, 
                                                          const fs::path matrixDirPath,
                                                          const bool nameByEdgeType) {
    string leftMatrixName = "";
    if (nameByEdgeType) {
        // Use matrixName up to the last '#' to define the name of the leftMatrix.
        leftMatrixName = matrixName.substr(0, matrixName.find_last_of('#'));
    } else {
        // Use matrixName except for the last letter to define the name of the leftMatrix.
        leftMatrixName = matrixName.substr(0, matrixName.length() - 1);
    }

    // Check if the file exists, if not, reverse the matrix name since it is assumed that either the matrix or its inverse exists
    fs::path leftMatrixPath = matrixDirPath / (leftMatrixName + ".mtx");
    bool reverseMatrix = false;
    ifstream leftMatrixFile(leftMatrixPath.string());
    if (!leftMatrixFile.good()) {
        // remove the "^-1" in the end of matrixName if nameByEdgeType is True. Otherwise simply reverse the matrixName
        if (nameByEdgeType) {
            leftMatrixName.erase(leftMatrixName.size() - 3);
            // if leftMatrixName is surrounded by parenthese also delete them
            if (leftMatrixName.front() == '(' && leftMatrixName.back() == ')') {
                leftMatrixName = leftMatrixName.substr(1, leftMatrixName.length() - 2);
            }
        } else {  
            reverse(leftMatrixName.begin(), leftMatrixName.end());
        } 
        reverseMatrix = true;
    }

    // This matrix is anyways of type unsigned long long and is cast to type long double later if 
    // weighted edges are used to represent proximity between objects.
    SparseMatrix<unsigned long long, RowMajor> leftMatrix;
    loadCommutingMatrix(leftMatrixName, datasetName, directory, leftMatrix);
    if (reverseMatrix) {
        leftMatrix = leftMatrix.transpose();
    }
    return leftMatrix;
}

// ----------------------------------- Instantiation of template functions --------------------------

template bool loadMatrix(const fs::path, 
                         SparseMatrix<unsigned long long, RowMajor>&);

template bool loadMatrix(const fs::path, 
                         SparseMatrix<long double, RowMajor>&);
