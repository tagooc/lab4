#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <fstream>

#include "include/method.h"

double f(double x) {
    return std::pow(x, 3) - 4*x + 2;
}

double f_deriv(double x) {
    return 3*x*x - 4;
}

double f_deriv2(double x) {
    return 6*x;
}

// Преобразованная функция φ(x)
double phi(double x) {
    return std::cbrt(4*x - 2); 
}

// Производная φ'(x)
double phi_deriv(double x) {
    return (4.0 / 3.0) * std::pow(4*x - 2, -2.0/3.0);
}


void basic(){
    std::ofstream file("table/Bisection_method.csv");

    file << "Iteration,A,B,Length,C,F(C)" << std::endl;

    file.close();

    std::ofstream file2("table/Simple_iteration.csv");

    file2 << "Iteration,X,F(X)" << std::endl;

    file2.close();

    std::ofstream file3("table/Newton_method.csv");

    file3 << "Iteration,X,F(X),Delta" << std::endl;

    file3.close();
}

void bisection_method(double a, double b, double ep, int max_N) {
    // Проверка условия существования корня
    if (f(a) * f(b) >= 0) {
        std::cout << "LOG: Ошибка: на концах интервала функция имеет одинаковые знаки!" << std::endl;
        return;
    }
    
    double c; // середина интервала
    int i = 0;
    
    
    // Итерационный процесс
    double fc = 0;
    while ((b - a) > 2 * ep && i < max_N) {
        c = (a + b) / 2.0;
        fc = f(c);
        
        // Проверка на достижение точности
        if (std::abs(fc) < ep) {
            break;
        }
        
        // Выбор нового интервала
        if (f(a) * fc < 0) {
            b = c;  
        } else {
            a = c;
        }
        i++;
        add_string_to_table_bisection("table/Bisection_method.csv", i, a, b, c, fc);

    }
    
}






void add_string_to_table_bisection(std::string filename, int i, double a, double b, double c, double fc){
    std::ofstream file(filename, std::ios::app);
    
    file << std::to_string(i) << "," << std::to_string(a) << "," << std::to_string(b) << "," << std::to_string(a-b) << "," << std::to_string(c) << "," << std::to_string(fc) << std::endl;
     
    file.close();
}




// Метод простой итерации
void simple_iteration(double x0, double ep, int max_iter) {
    double x_prev = x0;  
    double x_next;       
    int iter = 0;        
    bool found = false;  
    
    double deriv_val = std::abs(phi_deriv(x0));
    if (deriv_val >= 1.0) {
        std::cout << "ОШИБКА: |φ'(" << x0 << ")| = " << deriv_val << " >= 1" << std::endl;
        std::cout << "Сходимость не гарантирована!" << std::endl;
        return;
    }
    for (iter = 0; iter < max_iter; iter++) {
        x_next = phi(x_prev);
        
        double delta = std::abs(x_next - x_prev);
        double residual = std::abs(f(x_next));
        

        if (delta < ep || residual < ep) {
            found = true;
            break;
        }
        
        x_prev = x_next;
        add_string_to_table_iteration("table/Simple_iteration.csv", iter+1, x_next, f(x_next));
    }
    
    

}



void add_string_to_table_iteration(std::string filename, int i, double x_next, double fxn){
    std::ofstream file(filename, std::ios::app);
    
    file << std::to_string(i) << "," << std::to_string(x_next) << "," << std::to_string(fxn) << std::endl;
     
    file.close();
}






// Метод Ньютона
void newton_method(double x0, double ep, int max_iter) {
    double x_prev = x0;  // текущее приближение
    double x_next;       // следующее приближение
    int iter = 0;        // счетчик итераций
    bool found = false;  // флаг нахождения корня
    
    // Проверка производной в начальной точке
    double deriv_val = std::abs(f_deriv(x0));
    if (deriv_val < 1e-10) {
        std::cout << "ОШИБКА: f'(" << x0 << ") = " << deriv_val << " ≈ 0" << std::endl;
        std::cout << "Метод Ньютона не применим!" << std::endl;
        return;
    }
    
    // Проверка условия выбора начального приближения
    // Правило: f(x0) * f''(x0) > 0
    double check_cond = f(x0) * f_deriv2(x0);
    if (check_cond <= 0) {
        std::cout << "ПРЕДУПРЕЖДЕНИЕ: f(x0)*f''(x0) = " << check_cond << " ≤ 0" << std::endl;
        std::cout << "Начальное приближение может быть неудачным" << std::endl;
    }
    
    // Итерационный процесс
    for (iter = 0; iter < max_iter; iter++) {
        // Вычисляем значение функции и производной в текущей точке
        double fx = f(x_prev);
        double fpx = f_deriv(x_prev);
        
        // Проверка, что производная не слишком мала
        if (std::abs(fpx) < 1e-10) {
            std::cout << "ОШИБКА: f'(" << x_prev << ") ≈ 0 на итерации " << iter << std::endl;
            return;
        }
        
        // Формула Ньютона: x_next = x_prev - f(x_prev)/f'(x_prev)
        x_next = x_prev - fx / fpx;
        
        // Вычисляем разность между приближениями
        double delta = std::abs(x_next - x_prev);
        // Вычисляем невязку (значение функции)
        double residual = std::abs(f(x_next));
        
        // Проверяем критерии остановки
        if (delta < ep || residual < ep) {
            found = true;
            break;
        }
        
        // Проверка на расходимость (слишком большой шаг)
        if (delta > 1e6) {
            std::cout << "ОШИБКА: Расходимость метода на итерации " << iter << std::endl;
            return;
        }
        
        // Обновляем текущее приближение для следующей итерации
        x_prev = x_next;
        add_string_to_table_newton_method("table/Newton_method.csv", iter, x_next, f(x_next), delta);
    }
    
    
}

void add_string_to_table_newton_method(std::string filename, int i, double x_next, double fxn, double delta){
    std::ofstream file(filename, std::ios::app);
    
    file << std::to_string(i) << "," << std::to_string(x_next) << "," << std::to_string(fxn) <<  "," << std::to_string(delta) << std::endl;
     
    file.close();
}

