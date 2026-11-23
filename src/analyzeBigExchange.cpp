#include <iostream>
#include <map>
#include <vector>
#include <filesystem>
#include <Eigen/Sparse>
#include <unsupported/Eigen/SparseExtra> 
#include "DataHandler/DataParser.hpp"
#include "DataHandler/Preprocessor.hpp"
#include "Naive/NaivePPQuery.hpp"
#include "PPathSim/PPathSim.hpp"

namespace fs = std::filesystem;
using namespace Eigen;
using namespace std;
using std::chrono::high_resolution_clock;
using std::chrono::time_point;
using std::chrono::duration_cast;
using std::chrono::duration;
using std::chrono::milliseconds;
using std::chrono::seconds;

int main(int argc, char *argv[]) {

    fs::path allDatasetPath = argv[1];

    // Use PPathSim approach to obtain similarity scores
    SparseMatrix<unsigned long long, RowMajor> sparseMatrix = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                 "BigExchange", 
                                                                                                 "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                 "Geolocations_ESRI102017.csv",
                                                                                                 6250, 
                                                                                                 0,
                                                                                                 false,
                                                                                                 ',',
                                                                                                 true,
                                                                                                 true);

    SparseMatrix<unsigned long long, RowMajor> sparseMatrix1 = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                  "BigExchange", 
                                                                                                  "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                  "Geolocations_ESRI102017.csv",
                                                                                                  12500,
                                                                                                  0, 
                                                                                                  false,
                                                                                                  ',',
                                                                                                  true,
                                                                                                  true);

    SparseMatrix<unsigned long long, RowMajor> sparseMatrix2 = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                  "BigExchange", 
                                                                                                  "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                  "Geolocations_ESRI102017.csv",
                                                                                                  25000,
                                                                                                  0,
                                                                                                  false,
                                                                                                  ',',
                                                                                                  true,
                                                                                                  true);

    SparseMatrix<unsigned long long, RowMajor> sparseMatrix3 = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                  "BigExchange", 
                                                                                                  "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                  "Geolocations_ESRI102017.csv",
                                                                                                  50000,
                                                                                                  0, 
                                                                                                  false,
                                                                                                  ',',
                                                                                                  true,
                                                                                                  true);
  
    SparseMatrix<unsigned long long, RowMajor> sparseMatrix4 = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                  "BigExchange", 
                                                                                                  "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                  "Geolocations_ESRI102017.csv",
                                                                                                  100000,
                                                                                                  0, 
                                                                                                  false,
                                                                                                  ',',
                                                                                                  true,
                                                                                                  true);

    SparseMatrix<unsigned long long, RowMajor> sparseMatrix5 = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                  "BigExchange", 
                                                                                                  "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                  "Geolocations_ESRI102017.csv",
                                                                                                  200000,
                                                                                                  0, 
                                                                                                  false,
                                                                                                  ',',
                                                                                                  true,
                                                                                                  true);

    SparseMatrix<unsigned long long, RowMajor> sparseMatrix6 = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                  "BigExchange", 
                                                                                                  "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                  "Geolocations_ESRI102017.csv",
                                                                                                  400000,
                                                                                                  0, 
                                                                                                  false,
                                                                                                  ',',
                                                                                                  true,
                                                                                                  true);
   
    SparseMatrix<unsigned long long, RowMajor> sparseMatrix7 = loadPPathSimRangeQueryMatrixExtend (allDatasetPath, 
                                                                                                   "BigExchange", 
                                                                                                   "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                   "Geolocations_ESRI102017.csv",
                                                                                                   700000,
                                                                                                   0, 
                                                                                                   false,
                                                                                                   ',',
                                                                                                   true,
                                                                                                   true);

    SparseMatrix<unsigned long long, RowMajor> sparseMatrix8 = loadPPathSimRangeQueryMatrixExtend(allDatasetPath, 
                                                                                                  "BigExchange", 
                                                                                                  "find_material^-1#find_site#site_geolocation#geolocation_geolocation", 
                                                                                                  "Geolocations_ESRI102017.csv",
                                                                                                  99999999999999,
                                                                                                  0, 
                                                                                                  false,
                                                                                                  ',',
                                                                                                  true,
                                                                                                  true);
  
    vector<unsigned long long> deltas = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_6250.000000",
                                                   "BigExchange",
                                                   allDatasetPath);

    vector<unsigned long long> deltas1 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_12500.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    vector<unsigned long long> deltas2 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_25000.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    vector<unsigned long long> deltas3 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_50000.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    vector<unsigned long long> deltas4 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_100000.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    vector<unsigned long long> deltas5 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_200000.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    vector<unsigned long long> deltas6 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_400000.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    vector<unsigned long long> deltas7 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_700000.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    vector<unsigned long long> deltas8 = loadDeltas("find_material^-1#find_site#site_geolocation#geolocation_geolocationRangeQuery0.000000_99999999999999.000000",
                                                    "BigExchange",
                                                    allDatasetPath);

    
    int queryObject = 7; // 0 to 10, mapping (see order in Materials.csv) is:
    // 0 -> Copper (OHI)
    // 1 -> Rijckholt Flint
    // 2 -> Amphibolite (AHS)
    // 3 -> Ivory (Afr. Elephant)
    // 4 -> Lousberg Flint
    // 5 -> Jade Axes
    // 6 -> Spondylus
    // 7 -> Lapis Lazuli
    // 8 -> Shells
    // 9 -> Abensberg-Arnhofen Chert
    // 10 -> Cracow Jurassic Flint
    int k = 20;

    NaivePPStatistics naivePPStats;

    set<pair<double, int>, greater<>> results = NaivePPTopK(sparseMatrix,
                                                            deltas,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix.row(queryObject)),
                                                            deltas[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results1 = NaivePPTopK(sparseMatrix1,
                                                            deltas1,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix1.row(queryObject)),
                                                            deltas1[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results2 = NaivePPTopK(sparseMatrix2,
                                                            deltas2,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix2.row(queryObject)),
                                                            deltas2[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results3 = NaivePPTopK(sparseMatrix3,
                                                            deltas3,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix3.row(queryObject)),
                                                            deltas3[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results4 = NaivePPTopK(sparseMatrix4,
                                                            deltas4,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix4.row(queryObject)),
                                                            deltas4[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results5 = NaivePPTopK(sparseMatrix5,
                                                            deltas5,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix5.row(queryObject)),
                                                            deltas5[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results6 = NaivePPTopK(sparseMatrix6,
                                                            deltas6,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix6.row(queryObject)),
                                                            deltas6[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results7 = NaivePPTopK(sparseMatrix7,
                                                            deltas7,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix7.row(queryObject)),
                                                            deltas7[queryObject],
                                                            k,
                                                            naivePPStats);

    set<pair<double, int>, greater<>> results8 = NaivePPTopK(sparseMatrix8,
                                                            deltas8,
                                                            SparseVector<unsigned long long, RowMajor>(sparseMatrix8.row(queryObject)),
                                                            deltas8[queryObject],
                                                            k,
                                                            naivePPStats);

       



    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the ON SITE distance are:" << endl;

    for (const auto& result : results) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the LOCAL I distance are:" << endl;

    for (const auto& result : results1) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the LOCAL II distance are:" << endl;

    for (const auto& result : results2) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the REGIONAL I distance are:" << endl;

    for (const auto& result : results3) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the REGIONAL II distance are:" << endl;

    for (const auto& result : results4) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the INTERREGIONAL distance are:" << endl;

    for (const auto& result : results5) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the LONG DISTANCE distance are:" << endl;

    for (const auto& result : results6) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the CONTINENTAL distance are:" << endl;

    for (const auto& result : results7) {
        cout << result.second << ": " << result.first << endl;
    }

    cout << "\n2-HOP-DISTANCE: Objects most similar to object " << queryObject << " using the TRANSCONTINENTAL distance are:" << endl;

    for (const auto& result : results8) {
        cout << result.second << ": " << result.first << endl;
        }

   

}


