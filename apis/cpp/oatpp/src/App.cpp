#include "AppComponent.hpp"
#include "oatpp/Environment.hpp"

int main() {
    oatpp::Environment::init();
    
    oatpp::Environment::destroy();
}