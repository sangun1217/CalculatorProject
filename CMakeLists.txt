cmake_minimum_required(VERSION 3.10)
project(CalculatorProject)

# C++ 표준 설정
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Google Test 추가
add_subdirectory(googletest)

# 메인 계산기 실행파일
add_executable(calculator
    src/main.cpp
    src/calculator.cpp
)

# 테스트 실행파일 (Google Test 사용)
add_executable(test_calculator
    test/test_calculator.cpp
    src/calculator.cpp
)

# Google Test 라이브러리 링크
target_link_libraries(test_calculator gtest gtest_main gmock gmock_main)

# 실행파일 출력 디렉토리 설정
set_target_properties(calculator PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

set_target_properties(test_calculator PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

# Google Test 헤더 파일 경로 추가
target_include_directories(test_calculator PRIVATE
    ${CMAKE_SOURCE_DIR}/googletest/googletest/include
    ${CMAKE_SOURCE_DIR}/googletest/googlemock/include
)
