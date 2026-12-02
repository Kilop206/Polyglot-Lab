#include "./AppComponent.hpp"
#include "oatpp/Environment.hpp"

void run() {

    AppComponent components;

    server.run();
}

int main() {
    oatpp::Environment::init();
    
    run();

    oatpp::Environment::destroy();
}