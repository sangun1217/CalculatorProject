#include "../src/calculator.h"
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cmath>

// CalculatorTest 테스트 픽스처 클래스
class CalculatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 테스트 시작 전 설정 (필요시 사용)
    }

    void TearDown() override {
        // 테스트 종료 후 정리 (필요시 사용)
    }
};

// 덧셈 테스트
TEST_F(CalculatorTest, Addition) {
    EXPECT_DOUBLE_EQ(add(2.0, 3.0), 5.0);
    EXPECT_DOUBLE_EQ(add(-1.0, 1.0), 0.0);
    EXPECT_DOUBLE_EQ(add(0.0, 0.0), 0.0);
    EXPECT_DOUBLE_EQ(add(1.5, 2.5), 4.0);
    EXPECT_DOUBLE_EQ(add(-5.5, 3.2), -2.3);
}

// 뺄셈 테스트
TEST_F(CalculatorTest, Subtraction) {
    EXPECT_DOUBLE_EQ(subtract(5.0, 3.0), 2.0);
    EXPECT_DOUBLE_EQ(subtract(1.0, 1.0), 0.0);
    EXPECT_DOUBLE_EQ(subtract(0.0, 0.0), 0.0);
    EXPECT_DOUBLE_EQ(subtract(2.5, 1.5), 1.0);
    EXPECT_DOUBLE_EQ(subtract(-5.0, -3.0), -2.0);
}

// 곱셈 테스트
TEST_F(CalculatorTest, Multiplication) {
    EXPECT_DOUBLE_EQ(multiply(2.0, 3.0), 6.0);
    EXPECT_DOUBLE_EQ(multiply(-2.0, 3.0), -6.0);
    EXPECT_DOUBLE_EQ(multiply(0.0, 5.0), 0.0);
    EXPECT_DOUBLE_EQ(multiply(1.5, 2.0), 3.0);
    EXPECT_DOUBLE_EQ(multiply(-2.5, -4.0), 10.0);
}

// 나눗셈 테스트
TEST_F(CalculatorTest, Division) {
    EXPECT_DOUBLE_EQ(divide(6.0, 2.0), 3.0);
    EXPECT_DOUBLE_EQ(divide(-6.0, 2.0), -3.0);
    EXPECT_DOUBLE_EQ(divide(5.0, 2.0), 2.5);
    EXPECT_DOUBLE_EQ(divide(0.0, 5.0), 0.0);
    EXPECT_DOUBLE_EQ(divide(-10.0, 2.0), -5.0);

    // 0으로 나누기 테스트 (함수는 0을 반환하지만 경고 메시지가 출력됨)
    testing::internal::CaptureStdout();
    double result = divide(5.0, 0.0);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_DOUBLE_EQ(result, 0.0);
    EXPECT_THAT(output, testing::HasSubstr("0으로 나눌 수 없습니다"));
}

// 거듭제곱 테스트
TEST_F(CalculatorTest, Power) {
    EXPECT_DOUBLE_EQ(power(2.0, 3.0), 8.0);
    EXPECT_DOUBLE_EQ(power(3.0, 0.0), 1.0);
    EXPECT_DOUBLE_EQ(power(5.0, 1.0), 5.0);
    EXPECT_DOUBLE_EQ(power(2.0, -1.0), 0.5);
    EXPECT_DOUBLE_EQ(power(0.0, 5.0), 0.0);
}

// 제곱근 테스트
TEST_F(CalculatorTest, SquareRoot) {
    EXPECT_DOUBLE_EQ(squareRoot(4.0), 2.0);
    EXPECT_DOUBLE_EQ(squareRoot(9.0), 3.0);
    EXPECT_DOUBLE_EQ(squareRoot(0.0), 0.0);
    EXPECT_DOUBLE_EQ(squareRoot(2.0), std::sqrt(2.0));

    testing::internal::CaptureStdout();
    double result = squareRoot(-1.0);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_DOUBLE_EQ(result, 0.0);
    EXPECT_THAT(output, testing::HasSubstr("음수의 제곱근"));
}

// 각 연산별 매개변수화 테스트 픽스처
class AdditionParamTest : public ::testing::TestWithParam<std::tuple<double, double, double>> {};
class SubtractionParamTest : public ::testing::TestWithParam<std::tuple<double, double, double>> {};
class MultiplicationParamTest : public ::testing::TestWithParam<std::tuple<double, double, double>> {};
class DivisionParamTest : public ::testing::TestWithParam<std::tuple<double, double, double>> {};

// 덧셈 매개변수화 테스트
TEST_P(AdditionParamTest, ParametrizedAddition) {
    double a, b, expected;
    std::tie(a, b, expected) = GetParam();
    EXPECT_DOUBLE_EQ(add(a, b), expected);
}

// 뺄셈 매개변수화 테스트
TEST_P(SubtractionParamTest, ParametrizedSubtraction) {
    double a, b, expected;
    std::tie(a, b, expected) = GetParam();
    EXPECT_DOUBLE_EQ(subtract(a, b), expected);
}

// 곱셈 매개변수화 테스트
TEST_P(MultiplicationParamTest, ParametrizedMultiplication) {
    double a, b, expected;
    std::tie(a, b, expected) = GetParam();
    EXPECT_DOUBLE_EQ(multiply(a, b), expected);
}

// 나눗셈 매개변수화 테스트
TEST_P(DivisionParamTest, ParametrizedDivision) {
    double a, b, expected;
    std::tie(a, b, expected) = GetParam();
    EXPECT_DOUBLE_EQ(divide(a, b), expected);
}

// 덧셈 테스트 매개변수
INSTANTIATE_TEST_SUITE_P(
    AdditionTests,
    AdditionParamTest,
    ::testing::Values(
        std::make_tuple(2.0, 3.0, 5.0),      // 2 + 3 = 5
        std::make_tuple(-1.0, 1.0, 0.0),     // -1 + 1 = 0
        std::make_tuple(0.0, 0.0, 0.0),      // 0 + 0 = 0
        std::make_tuple(1.5, 2.5, 4.0),      // 1.5 + 2.5 = 4.0
        std::make_tuple(10.0, 5.0, 15.0)     // 10 + 5 = 15
    )
);

// 뺄셈 테스트 매개변수
INSTANTIATE_TEST_SUITE_P(
    SubtractionTests,
    SubtractionParamTest,
    ::testing::Values(
        std::make_tuple(5.0, 3.0, 2.0),      // 5 - 3 = 2
        std::make_tuple(1.0, 1.0, 0.0),      // 1 - 1 = 0
        std::make_tuple(0.0, 0.0, 0.0),      // 0 - 0 = 0
        std::make_tuple(2.5, 1.5, 1.0),      // 2.5 - 1.5 = 1.0
        std::make_tuple(-5.0, -3.0, -2.0)    // -5 - (-3) = -2
    )
);

// 곱셈 테스트 매개변수
INSTANTIATE_TEST_SUITE_P(
    MultiplicationTests,
    MultiplicationParamTest,
    ::testing::Values(
        std::make_tuple(2.0, 3.0, 6.0),      // 2 * 3 = 6
        std::make_tuple(-2.0, 3.0, -6.0),    // -2 * 3 = -6
        std::make_tuple(0.0, 5.0, 0.0),      // 0 * 5 = 0
        std::make_tuple(1.5, 2.0, 3.0),      // 1.5 * 2 = 3.0
        std::make_tuple(-2.5, -4.0, 10.0)    // -2.5 * (-4) = 10
    )
);

// 나눗셈 테스트 매개변수
INSTANTIATE_TEST_SUITE_P(
    DivisionTests,
    DivisionParamTest,
    ::testing::Values(
        std::make_tuple(6.0, 2.0, 3.0),      // 6 / 2 = 3
        std::make_tuple(-6.0, 2.0, -3.0),    // -6 / 2 = -3
        std::make_tuple(5.0, 2.0, 2.5),      // 5 / 2 = 2.5
        std::make_tuple(0.0, 5.0, 0.0),      // 0 / 5 = 0
        std::make_tuple(-10.0, 2.0, -5.0)    // -10 / 2 = -5
    )
);

// 메인 함수
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
