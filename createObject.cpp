#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ifstream fil("cObject.txt");
    std::string rad;

    if (!fil.is_open()) {
        std::cerr << "Kunde inte öppna filen!" << std::endl;
        return 1;
    }

    
    while (std::getline(fil, rad)) {
        std::cout << rad << std::endl;
    }

    fil.close();
    return 0;
}
