cmake_minimum_required(VERSION 3.16)
project(FeedArbitration)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PcapPlusPlus REQUIRED)
find_package(GTest REQUIRED)

# Define the executable target. 
add_executable(feedarbitration.tsk 
    src/ordersengine.m.cpp
    src/ordersengine_feedarbitrator.cpp
    src/ordersengine_mdp3parser.cpp)
    
target_link_libraries(feedarbitration.tsk PUBLIC     
        PcapPlusPlus::Pcap++
        PcapPlusPlus::Packet++
        PcapPlusPlus::Common++)

target_include_directories(feedarbitration.tsk PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)


# Unit tests

add_executable(feedarbitrator.t.tsk 
    unittests/ordersengine_feedarbitrator.t.cpp 
    src/ordersengine_feedarbitrator.cpp)

target_link_libraries(feedarbitrator.t.tsk PRIVATE 
    GTest::GTest 
    GTest::Main)

target_include_directories(feedarbitrator.t.tsk PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

