#include "oatpp/Environment.hpp"

#include "./AppComponent.hpp"
#include "./db/DatabaseClient.hpp"
#include "./dto/DTOs.hpp"

void setupDatabase() {
    auto connectionProvider = std::make_shared<oatpp::postgresql::ConnectionProvider>(
        "postgresql://Kilop206:a80b863bab1b90359945df5c03af46efdd2cb0d8b244b1b2b95c2189a287dc76@localhost:54321/polyglot_db"
    );

    auto connectionPool = oatpp::postgresql::ConnectionPool::createShared(
        connectionProvider,
        10 /* maxConnections */,
        std::chrono::seconds(5) /* connectionTTL */
    );

    auto executor = std::make_shared<oatpp::postgresql::Executor>(connectionPool);

    auto dbClient = std::make_shared<DatabaseClient>(executor);
}


void run() {

    AppComponent components;
}

int main() {
    oatpp::Environment::init();
    
    run();

    oatpp::Environment::destroy();
}