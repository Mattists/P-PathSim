add_subdirectory(DataHandler)
add_subdirectory(Naive)
add_subdirectory(PPathSim)
add_subdirectory(RTree)

add_executable(preprocessBigExchange preprocessBigExchange.cpp)
add_executable(analyzeBigExchange analyzeBigExchange.cpp)

target_link_libraries(preprocessBigExchange
        NaiveQuery
        DataHandler
	PPathSim
)

target_link_libraries(analyzeBigExchange
        NaiveQuery
        DataHandler
	PPathSim
)
