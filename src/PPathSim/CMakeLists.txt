
add_library(PPathSim      	   
	    PPathSim.cpp
            PPathSim.hpp
	    PPathSimHelper.cpp
	    PPathSimHelper.hpp
)

target_link_libraries(PPathSim
        	      RTree
		      DataHandler
)

target_include_directories(DataHandler PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_include_directories(DataHandler PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/RTree")
target_include_directories(DataHandler PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/DataHandler")