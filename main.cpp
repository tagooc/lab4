#include <iostream>
#include <cmath>
#include <iomanip>

#include "include/method.h"


int main() {

    basic();
    // Параметры метода
    double a = 1.0;          // левая граница
    double b = 2.0;          // правая граница
    double ep = 1e-6;   // точность
    int max_N = 50; // максимальное число итераций
    
    

    bisection_method(a, b, ep, max_N);

    simple_iteration((a+b)/2, ep, max_N);
    
    newton_method(b, ep, max_N);
    
    return 0;
}