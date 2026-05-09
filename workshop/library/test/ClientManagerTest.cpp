#include <boost/test/unit_test.hpp>
#include "managers/ClientManager.h"
#include "model/Address.h"
#include "model/ClientType.h"

struct ClientManagerFixture {
    ClientManager manager;
    AddressPtr testAddress;

    ClientManagerFixture() {
        testAddress = std::make_shared<Address>("Lodz", "Piotrkowska", "1");
    }
    ~ClientManagerFixture() {}
};

BOOST_FIXTURE_TEST_SUITE(ClientManagerTestSuite, ClientManagerFixture)

BOOST_AUTO_TEST_CASE(RegisterClientTest) {
    ClientPtr c1 = manager.registerClient("Walter", "White", "123", testAddress);
    BOOST_TEST_REQUIRE(c1 != nullptr);
    BOOST_TEST(c1->getPersonalID() == "123");
    BOOST_TEST(manager.findAllClients().size() == 1);

    ClientPtr c2 = manager.registerClient("Jesse", "Pinkman", "123", testAddress);
    BOOST_TEST(c1 == c2);
    BOOST_TEST(manager.findAllClients().size() == 1);
}

BOOST_AUTO_TEST_CASE(UnregisterAndFindTest) {
    ClientPtr c1 = manager.registerClient("Walter", "White", "111", testAddress);
    ClientPtr c2 = manager.registerClient("Jesse", "Pinkman", "222", testAddress);
    
    BOOST_TEST(manager.findAllClients().size() == 2);

    manager.unregisterClient(c1);


    BOOST_TEST(c1->isArchive() == true);
    BOOST_TEST(manager.findAllClients().size() == 1);
    

    BOOST_TEST(manager.getClient("111") != nullptr);
}

BOOST_AUTO_TEST_CASE(FindClientsLambdaTest) {
    manager.registerClient("A", "B", "111", testAddress);
    manager.registerClient("C", "D", "222", testAddress);
    
    auto found = manager.findClients([](ClientPtr c){ return c->getFirstName() == "A"; });
    BOOST_TEST(found.size() == 1);
    BOOST_TEST(found[0]->getPersonalID() == "111");
}

BOOST_AUTO_TEST_SUITE_END()