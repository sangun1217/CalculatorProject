#include "calculator.h"

// 메인 함수: 프로그램의 시작점
int main() {
    std::cout << "=== 콘솔 사칙 연산 계산기 ===" << std::endl; // 프로그램 시작 메시지 출력
    std::cout << "덧셈(+), 뺄셈(-), 곱셈(*), 나눗셈(/), 거듭제곱(^), 제곱근(s)이 가능합니다." << std::endl; // 사용 가능한 연산 설명
    std::cout << std::endl; // 빈 줄 출력

    // 첫 번째 숫자 입력받기
    double firstNumber = getNumber();

    // 연산자 입력받기
    char operation = getOperator();

    // 두 번째 숫자 입력받기
    double secondNumber = getNumber();

    double result;    // 계산 결과를 저장할 변수

    // 입력받은 연산자에 따라 적절한 계산 함수 호출
    switch (operation) {
        case '+':     // 덧셈 연산 선택
            result = add(firstNumber, secondNumber);
            break;
        case '-':     // 뺄셈 연산 선택
            result = subtract(firstNumber, secondNumber);
            break;
        case '*':     // 곱셈 연산 선택
            result = multiply(firstNumber, secondNumber);
            break;
        case '/':     // 나눗셈 연산 선택
            result = divide(firstNumber, secondNumber);
            if (secondNumber == 0) { // 0으로 나누기 오류 처리
                return 1; // 프로그램 비정상 종료
            }
            break;
        case '^':     // 거듭제곱 연산 선택
            result = power(firstNumber, secondNumber);
            break;
        case 's':     // 제곱근 연산 선택 (첫 번째 숫자에 대해 계산)
            result = squareRoot(firstNumber);
            break;
        default:      // 예외 상황 (이론적으로 도달하지 않음)
            std::cout << "알 수 없는 오류가 발생했습니다." << std::endl;
            return 1;
    }

    // 계산 결과 출력
    std::cout << std::endl; // 빈 줄 출력
    std::cout << "결과: " << firstNumber << " " << operation << " " << secondNumber << " = " << result << std::endl;

    // 프로그램 종료 메시지
    std::cout << std::endl; // 빈 줄 출력
    std::cout << "계산이 완료되었습니다. 프로그램을 종료합니다." << std::endl;

    return 0; // 프로그램 정상 종료
}
