
add_library(DataHandler
        DataParser.hpp
        DataParser.cpp
        Preprocessor.hpp
        Preprocessor.cpp
        utils.hpp
)

target_include_directories(DataHandler PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")