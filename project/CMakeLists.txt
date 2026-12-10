cmake_minimum_required(VERSION 3.16)

project(PadelCourtBookingSystem LANGUAGES CXX)

add_executable(padel_court_booking_system main.cpp)
target_compile_features(padel_court_booking_system PRIVATE cxx_std_20)
