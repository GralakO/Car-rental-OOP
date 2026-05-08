#include <boost/test/unit_test.hpp>
#include "repositories/StorageContainer.h"
#include "model/Client.h"

bool findWalterPredicate(ClientPtr c) {
    return c->getFirstName() == "Walter";
}

struct RepositoryFixture {
    StorageContainer* container;

    RepositoryFixture() {
        container = new StorageContainer();
    }
    ~RepositoryFixture() {
        delete container;
    }
};

BOOST_FIXTURE_TEST_SUITE(RepositoryTestSuite, RepositoryFixture)

BOOST_AUTO_TEST_CASE(AddAndSizeTest) {
    ClientRepository* repo = container->getClientRepository();
    int initialSize = repo->size();

    repo->add(nullptr); // tu powinno zignorowac (jesli dobrze napisalem)
    BOOST_TEST(repo->size() == initialSize);
}

BOOST_AUTO_TEST_CASE(GetNegativeTest) {
    ClientRepository* repo = container->getClientRepository();
    BOOST_TEST(repo->get(-1) == nullptr);
    BOOST_TEST(repo->get(1000) == nullptr);
}

BOOST_AUTO_TEST_CASE(FindAllTest) {
    ClientRepository* repo = container->getClientRepository();
    std::vector<ClientPtr> allClients = repo->findAll();
    BOOST_TEST(allClients.size() == repo->size());
}

BOOST_AUTO_TEST_CASE(FindByPredicateTest) {
    ClientRepository* repo = container->getClientRepository();
    std::vector<ClientPtr> found = repo->findBy(findWalterPredicate);

    BOOST_TEST(found.size() == 1);
    BOOST_TEST(found[0]->getFirstName() == "Walter");
}

BOOST_AUTO_TEST_SUITE_END()
