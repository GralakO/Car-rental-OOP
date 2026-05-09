cmake_minimum_required(VERSION 3.10)
project(Library)

add_compile_options(-Wall -Wextra -Werror)

set(SOURCE_FILES
    src/model/Client.cpp
    src/model/Address.cpp
	src/model/Rent.cpp
	src/model/Vehicle.cpp
	src/model/Bicycle.cpp
	src/model/MotorVehicle.cpp
	src/model/Moped.cpp
	src/model/Car.cpp
	src/model/ClientType.cpp
        include/model/Client.h
        include/model/Address.h
		include/model/Rent.h
		include/model/Vehicle.h
		include/model/Bicycle.h
		include/model/MotorVehicle.h
		include/model/Moped.h
		include/model/Car.h
		include/model/ClientType.h
		    src/repositories/ClientRepository.cpp
			src/repositories/VehicleRepository.cpp
			src/repositories/RentRepository.cpp
			src/StorageContainer.cpp
			    include/repositories/ClientRepository.h
				include/repositories/VehicleRepository.h
				include/repositories/RentRepository.h
				include/StorageContainer.h
		include/managers/ClientManager.h
		src/managers/ClientManager.cpp
		src/managers/VehicleManager.cpp
		include/managers/VehicleManager.h
		include/managers/RentManager.h
		src/managers/RentManager.cpp
)

# Utwórz bibliotekę typu STATIC, SHARED albo MODULE ze wskazanych źródeł
add_library(Library ${SOURCE_FILES})

target_include_directories(Library PUBLIC include)

#TESTING
enable_testing()

cmake_policy(SET CMP0167 OLD)
find_package (Boost COMPONENTS unit_test_framework REQUIRED)

include_directories(
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${Boost_INCLUDE_DIRS}
)

target_link_libraries(Library PUBLIC ${Boost_LIBRARIES})

set(SOURCE_TEST_FILES
test/master.cpp
test/ClientTest.cpp
test/AddressTest.cpp
test/RentTest.cpp
test/VehicleTest.cpp
test/RepositoryTest.cpp
		test/ClientManagerTest.cpp
		test/VehicleManagerTest.cpp
		test/RentManagerTest.cpp

)

add_executable (LibraryTester ${SOURCE_TEST_FILES})

#dołącz bibliotekę z testowanymi klasami oraz bibliotekę boost.test do programu testów
target_link_libraries (LibraryTester
        Library
        ${Boost_LIBRARIES}
)

#dodaj test LibraryTest. Instrukcji cmake add_test może być wiele.
#Dodatkowe parametry wpływają na szczegółowość generowanego raportu. Standardowo znajduje się on w Testing/Temporary.
add_test(LibraryTest LibraryTester
        --report_level=detailed
        --log_level=all
        --color_output=yes
)


add_custom_target(check ${CMAKE_COMMAND} -E env CTEST_OUTPUT_ON_FAILURE=1 BOOST_TEST_LOG_LEVEL=all
        ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION> --verbose
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
