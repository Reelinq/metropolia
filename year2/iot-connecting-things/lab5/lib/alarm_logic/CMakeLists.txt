add_library(alarm_logic STATIC
	src/alarm_logic.cpp
)

target_include_directories(alarm_logic PUBLIC
	${CMAKE_CURRENT_LIST_DIR}/include
)

target_compile_features(alarm_logic PUBLIC
	cxx_std_17
)
