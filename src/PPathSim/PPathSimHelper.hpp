#ifndef PPATHSIMHELPER_HPP
#define PPATHSIMHELPER_HPP

#include <Eigen/Sparse>
#include <set>
#include <string>
#include <filesystem>
#include "../RTree/RTree.h"

using namespace Eigen;
using namespace std;

namespace fs = std::filesystem;

// Define a global constant for the dimensionality of the features used to compute the proxcimity using feature values for PPathSim
constexpr size_t DIMENSIONALITY = 2;

// A class that holds the path and matrix names used to store the matrices created by the PPathSim approach.
class PathManager {
private:
    std::string nameAdd;
    std::string name;
    fs::path datasetPath;
    fs::path matrixDirPath;
    fs::path matrixPath;
    fs::path attributeFilePath;

public:
    PathManager(const std::string& queryType,
                const std::string& matrixName, 
                const std::string& directory, 
                const std::string& datasetName,
                const std::string& attributeFileName, 
                const std::string& paramStr = "");

    std::string getNameAdd() const;
    std::string getName() const;
    fs::path getDatasetPath() const;
    fs::path getMatrixDirPath() const;
    fs::path getMatrixPath() const;
    fs::path getAttributeFilePath() const;
};

// Define a map containing a matrix with a fixed number of columns and a variable number of rows.
// This matrix is used to efficiently gain the (coordinate) values associated with the currently 
// considered object to determine its proximity to other objects.
class ValueMatrix {
private:
    map<int, vector<double>> data;
    size_t cols;

public:
    // Constructor that fixes the number of columns (excluding the ID column)
    ValueMatrix() : cols(DIMENSIONALITY) {}

    // Method to add a row with ID and values
    void addRow(int id, const double row[DIMENSIONALITY]) {
        std::vector<double> rowVector(row, row + DIMENSIONALITY); // Transform to std::vector
        if (rowVector.size() != cols) {
            cerr << "Error: Row size (" << rowVector.size() << ") does not match the number of columns (" << cols << ")!" << endl;
            return;
        }
        data[id] = rowVector;
    }

    // Method to obtain the number of rows
    size_t rowCount() const {
        return data.size();
    }

    // Method to obtain the number of columns
    size_t colCount() const {
        return cols;
    }

    // Method to obtain the columns given the UNIQUE ID
    vector<double> getColumnsByID(int id) const {
        auto it = data.find(id);
        if (it != data.end()) {
            return it->second;
        }
        cerr << "Warning: ID " << id << " not found in ValueMatrix" << endl;
        return {};  // Return an empty vector and check the result of this function for not being empty
    }
};

// Define the R-tree type. It stores IDs of type int together with a specified number (DIMENSIONALITY) features of type double.
typedef RTree<int, double, DIMENSIONALITY> Tree;

Tree
CreateRTree(const string& directory,
            const string& datasetName,
            const string& attributeFileName,
            const char delimiter = ',');

bool
MySearchCallback(int id);


bool processLine(int& id, 
                 double coords[DIMENSIONALITY],
                 const string line,
                 const int lineCount,
                 const char delimiter = ',');


template <typename T = unsigned long long>
bool loadMatrix(const fs::path matrixPath, 
                SparseMatrix<T, RowMajor>& sparseMatrix);


SparseMatrix<unsigned long long, RowMajor> loadLeftMatrix(const string& directory, 
                                                          const string& datasetName, 
                                                          const string& matrixName, 
                                                          const fs::path matrixDirPath,
                                                          const bool nameByEdgeType = false);

#endif //PPATHSIMHELPER_HPP