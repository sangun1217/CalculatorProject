#include "calculator.h"

// 함수 구현: 덧셈 연산을 수행하는 함수
double add(double a, double b) {
    return a + b;     // 두 숫자의 합을 반환
}

// 함수 구현: 뺄셈 연산을 수행하는 함수
double subtract(double a, double b) {
    return a - b;     // 첫 번째 숫자에서 두 번째 숫자를 뺀 결과를 반환
}

// 함수 구현: 곱셈 연산을 수행하는 함수
double multiply(double a, double b) {
    return a * b;     // 두 숫자의 곱을 반환
}

// 함수 구현: 나눗셈 연산을 수행하는 함수
double divide(double a, double b) {
    if (b == 0) {     // 두 번째 숫자가 0인지 확인 (0으로 나누기 방지)
        std::cout << "오류: 0으로 나눌 수 없습니다!" << std::endl; // 오류 메시지 출력
        return 0;     // 0 반환 (오류 상황)
    }
    return a / b;     // 두 숫자의 나눗셈 결과를 반환
}

// 함수 구현: 거듭제곱 연산을 수행하는 함수
double power(double base, double exp) {
    return std::pow(base, exp);
}

// 함수 구현: 제곱근 연산을 수행하는 함수
double squareRoot(double a) {
    if (a < 0) {
        std::cout << "오류: 음수의 제곱근은 계산할 수 없습니다!" << std::endl;
        return 0;
    }
    return std::sqrt(a);
}

// 함수 구현: 사용자에게 숫자를 입력받는 함수
double getNumber() {
    double num;       // 입력받을 숫자를 저장할 변수
    std::cout << "숫자를 입력하세요: "; // 사용자에게 입력 안내 메시지 출력
    std::cin >> num;  // 표준 입력에서 숫자 입력받기

    // 입력이 실패했는지 확인 (숫자가 아닌 값이 입력된 경우)
    if (std::cin.fail()) {
        std::cin.clear(); // 입력 스트림의 오류 상태 초기화
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 잘못된 입력 무시
        std::cout << "유효하지 않은 입력입니다. 숫자를 입력해주세요." << std::endl; // 오류 메시지 출력
        return getNumber(); // 재귀적으로 다시 입력받기
    }

    return num;       // 유효한 숫자 반환
}

// 함수 구현: 사용자에게 연산자를 입력받는 함수
char getOperator() {
    char op;          // 입력받을 연산자를 저장할 변수
    std::cout << "연산자를 입력하세요 (+, -, *, /): "; // 사용자에게 연산자 입력 안내
    std::cin >> op;   // 표준 입력에서 연산자 입력받기

    // 입력받은 연산자가 유효한지 확인
    if (op != '+' && op != '-' && op != '*' && op != '/' && op != '^' && op != 's') {
        std::cout << "유효하지 않은 연산자입니다. +, -, *, / 중 하나를 입력해주세요." << std::endl; // 오류 메시지 출력
        return getOperator(); // 재귀적으로 다시 입력받기
    }

    return op;        // 유효한 연산자 반환
}
