#ifndef DATAHANDLER_UTILS_HPP
#define DATAHANDLER_UTILS_HPP

#include <vector>
#include <string>
#include <sstream>


using namespace std;


/**
 * Split a string into a vertexRow
 * @param s
 * @param delimiter
 * @return
 */
inline vector<string> split(const string &s, char delimiter) {
    vector<string> splits;
    string split;
    istringstream stringStream(s);
    while (getline(stringStream, split, delimiter)) {
        splits.push_back(split);
    }
    return splits;
}


/**
 * Serialize an vertexRow to string
 * @param vector
 * @return
 */
template <typename T = unsigned long long>
inline string serialize(vector<T> vector) {
    stringstream s;
    for (int i = 0; i < vector.size(); i++) {
        s << vector[i];
        if (i + 1 < vector.size()) {
            s << ',';
        }
    }
    return s.str();
}


/**
 * Deserialize an vertexRow
 * @param s
 * @return
 */
template <typename T = unsigned long long>
inline vector<T> deserialize(const string &s) {
    vector<string> result = split(s, ',');
    vector<T> output;
    for (auto &i: result) {
        output.emplace_back(stoul(i));
    }
    return output;
}


/**
 * Calculate the diagonalVector for a given sparse Matrix
 * @param sparseMatrix the sparse matrix where we will retrieve the diagonalValues from
 * @param diagonalValues the already initialized array that we will just put numbers into
 */
template <typename T = unsigned long long>
inline vector<T> diagonalMatrix(SparseMatrix<T, RowMajor> &sparseMatrix) {
    vector<T> diagonalValues;
    for (int i = 0; i < sparseMatrix.rows(); i++) {
        diagonalValues.push_back(sparseMatrix.row(i).dot(sparseMatrix.row(i)));
    }
    return diagonalValues;
}



// ----------------------------------- Instantiation of template functions --------------------------


template string serialize(vector<unsigned long long> vector);


template string serialize(vector<long double> vector);


template vector<unsigned long long> deserialize(const string &s);


template vector<long double> deserialize(const string &s);


template vector<unsigned long long> diagonalMatrix(SparseMatrix<unsigned long long, RowMajor> &sparseMatrix);


template vector<long double> diagonalMatrix(SparseMatrix<long double, RowMajor> &sparseMatrix);


#endif //DATAHANDLER_UTILS_HPP
