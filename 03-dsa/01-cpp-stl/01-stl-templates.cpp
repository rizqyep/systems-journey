#include <iostream>

// sample adds function without template
int addInt(int a, int b){
    return a + b;
}

float addFloat(float a, float b){
    return a + b;
}

// with templates , its basically a generics
// template <typename T>
// T add (T a, T b){
//     return a + b;
// }

// template <typename T>
// T subtract(T a, T b){
//     return a - b;
// }

// example template class
//
// a templated class, basically can use the `templated`
// data types into the methods or functions inside of it
template <typename T>
class Calculator {
public:
    T add (T a, T b){
        return a + b;
    }

    T subtract(T a, T b){
        return a - b;
    }
};

int main(){
    // std::cout << add(5, 7) << std::endl;
    // std::cout << add(5.3, 7.7) << std::endl;

    // std::cout << subtract(7 , 5) << std::endl;
    // std::cout << subtract(7.2 , 5.1) << std::endl;
    Calculator<int> intCalculator;
    Calculator<float> floatCalculator;

    std::cout << intCalculator.add(2,5) << std::endl;
    std::cout << intCalculator.subtract(2,5) << std::endl;

    std::cout << floatCalculator.add(2.1,5.2) << std::endl;
    std::cout << floatCalculator.subtract(2.2,5.1) << std::endl;

    return 0;
}
