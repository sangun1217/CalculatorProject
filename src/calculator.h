#pragma once

#include <iostream>
#include <limits>
#include <cmath>

// 사칙 연산 함수 선언들
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);

// 추가 연산 함수 선언들
double power(double base, double exp);
double squareRoot(double a);

// 사용자 입력 함수 선언들
double getNumber();
char getOperator();
