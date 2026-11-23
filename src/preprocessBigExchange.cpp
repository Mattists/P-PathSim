#include <iostream>
#include <filesystem>
#include "DataHandler/DataParser.hpp"
#include "DataHandler/Preprocessor.hpp"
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

    time_point<high_resolution_clock> t1, t2;

    if (argc != 2) {
        cout << "Usage: ./preprocessBigExchange2Hop.cpp <path_to_all_datasets>" << endl;
        return 1;
    }

    map<string, vector<string>> metaPathsPerDataset = {
            {"BigExchange",       {"find_material^-1#find_site#site_geolocation", "material_materialprocessingrank^-1#find_material^-1#find_site#site_geolocation", "material_materialcreationrank^-1#find_material^-1#find_site#site_geolocation",
                                   "find_material^-1#find_site#site_timeperiod", "material_materialprocessingrank^-1#find_material^-1#find_site#site_timeperiod", "material_materialcreationrank^-1#find_material^-1#find_site#site_timeperiod"}}
    };

    // preprocess all datasets in the directory specified by the first command line argument
    fs::path allDatasetPath = argv[1];
    for (const auto &entry : fs::directory_iterator(allDatasetPath)) {
        string datasetName = entry.path().filename();
        cout << "Preprocessing " << datasetName << "..." << endl;
        t1 = high_resolution_clock::now();
        if (datasetName == "BigExchange") {
            preprocessDataset(datasetName, allDatasetPath, true);
        } else {
            preprocessDataset(datasetName, allDatasetPath);
        }
        t2 = high_resolution_clock::now();
        auto duration = duration_cast<milliseconds>(t2 - t1).count();
        cout << "... preprocessing of " << datasetName << " complete after " << duration << "ms." << endl;
    }

    // generate the partial commuting matrices for specified datasets
    for (auto &[dataset, metaPaths]: metaPathsPerDataset) {
        if (dataset == "BigExchange") {
            generatePartialCommutingMatrix<unsigned long long>(dataset, allDatasetPath, metaPaths, true);
        } else {
            generatePartialCommutingMatrix<unsigned long long>(dataset, allDatasetPath, metaPaths);
        }
    }

    // TODO: Time Period overlap??

}
