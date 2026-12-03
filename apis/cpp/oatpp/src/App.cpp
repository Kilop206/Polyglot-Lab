#include "oatpp/Environment.hpp"

#include "./AppComponent.hpp"
#include "./dto/DTOs.hpp"

void run() {

    AppComponent components;
}

int main() {
    oatpp::Environment::init();
    
    run();

    oatpp::Environment::destroy();
}