# PathSim4BigExchange

## About

The preliminary code of an extension of [PathSim](https://dl.acm.org/doi/abs/10.14778/3402707.3402736) to incorporate (spatial) proximity to allow inexact matches used in the paper [A Network View on the Big Exchange Project: Integrating and Analysing Heterogeneous Datasets](https://doi.org/10.5334/jcaa.262).

An adapted version can be found at [GitHub](https://github.com/Mattists/Co-Location-Similarity-Search-with-Semantic-Constraints) accompanying the paper [Co-Location Similarity Search with Semantic Constraints](https://doi.org/10.1145/3849732.3857327).


## Setting Up for Local Development

Follow the steps below to set up and run the project on your local machine:

1. Install an IDE like [CLion](https://learn.microsoft.com/en-us/windows/wsl/install) or [VSCode](https://code.visualstudio.com/) (optional; if you plan to develop).
    If you work on Windows, you might want to install [WSL](https://learn.microsoft.com/en-us/windows/wsl/install) for simpler compilation in Linux.
    
2. Install Essential Libraries:

     Install the [Boost](https://robots.uc3m.es/installation-guides/install-boost.html) and [Eigen](https://robots.uc3m.es/installation-guides/install-eigen.html) C++ libraries.
     Depending on your operating system, the installation process might vary.
     This is the process on Ubuntu:

      ```bash
      sudo apt install libboost-all-dev
      sudo apt install libeigen3-dev
      ```

3. Install CMake:
    CMake is a cross-platform build system.
    Depending on your operating system, the installation process might vary:
    This is the process on Ubuntu:

    ```bash
    sudo apt install cmake
    ```

4. Build the project:
    ```bash
    ~/.../SpatialPathSim4BigExchange$ cmake -S . -B build
    ~/.../SpatialPathSim4BigExchange$ cd build
    ~/.../SpatialPathSim4BigExchange/build$ make
    ```

5. Preprocess the datasets:
    ```bash
    ~/.../SpatialPathSim4BigExchange/build/src$ ./preprocessBigExchange <path/to/Datasets>
    ```
   This will take a couple of minutes, depending on the datasets.

6. Analyze the dataset:
    ```bash
    ~/.../SpatialPathSim4BigExchange/build/src/$ ./analyzeBigExchange <path/to/Datasets>
    ```


## Format of Datasets

All datasets are contained in their respectively named directories and should all contain the files `nodes.csv`, `node_types.csv`, `edges.csv`, `edge_types.csv` and `schema.csv` as defined in the [HIN Datasets Git repository](https://git.informatik.uni-kiel.de/ag-ai/hin-datasets).
The format and contents of these files is described in greater detail below.

### nodes.csv

Each line contains a node type ID as integers.
The node IDs start implicitly with 0, are sorted in ascending order, and are continuous.
For example, if line 42 (assuming the fist line is numbered with 0) contains `5\n`, this signifies that node 42 has the fifth node type, which is explained in node_types.csv.

### node_types.csv

Each line contains a node type name.
The type IDs implicitly start with 0, are sorted in ascending order, and are continuous.
For example, the 5th line `author\` (index 6 as line numbers start with 0) signifies that the fifth node type has the name 'author'.
Hence, node 42 from the previous example is an author-type node.
In some files, the name of the node type is given by a number.
In this case the meaning of the node type is unknown.


### edges.csv

Each line contains a source node ID, an edge type ID, and destination node IDs, all encoded as integers and separated by comma.
The edge IDs are implicitly assumed in ascending, continuous fashion, startting with 0, and sorted by source node ID primarily and destination node ID secondly.
For example, the 108th line  `69,2,420\n` signifies that the 108th edge of the second edge type points from node 69 to node 420. Nice.

### edge_type.csv

Each line contains an edge type name.
The type IDs implicitly start with 0, are sorted in ascending order, and are continuous.
For example, the line 2 `write\n` signifies that the second edge type has the name 'write'.
Hence, edge 108 from the previous example is a write-type node that connects author 69 to paper 420.
In some files, the name of the edge type is given by a number.
In this case the meaning of the edge type is unknown.

### schema.csv

Each line contains a source node type ID, and a destination type ID, separated by comma.
The lines are sorted by the edge type ID primarily, and secondly by source node type (in case of symmetric relations split into two edge types).
For example, the first line (i.e. line 0) `1,3\n` signifies that the 0th allowed edge type points from nodes of type 1 to nodes of type 3.
