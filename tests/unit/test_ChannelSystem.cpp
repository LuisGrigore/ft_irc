#include "managers/ChannelSystem.hpp"

#include "CppUTest/TestHarness.h"

#undef new

#include <set>
#include <string>

TEST_GROUP(ChannelSystem) {
    ClientRegistry* clientRegistry;
    PendingIOManager* pendingIOManager;
    ChannelRegistry* channelRegistry;
    ChannelMembershipManager* channelMembershipManager;
    ChannelSettingsManager* channelSettingsManager;
    ChannelBroadcastManager* channelBroadcastManager;
    ChannelSystem* channelSystem;

    void setup() {
        clientRegistry = new ClientRegistry();
        channelRegistry = new ChannelRegistry();
        channelMembershipManager = new ChannelMembershipManager(*channelRegistry, *clientRegistry);
        pendingIOManager = new PendingIOManager(*clientRegistry);
        channelSettingsManager = new ChannelSettingsManager(*channelRegistry);
        channelBroadcastManager = new ChannelBroadcastManager(*channelRegistry, *pendingIOManager);
        channelSystem = new ChannelSystem(*channelMembershipManager, *channelSettingsManager,
                                          *channelRegistry, *channelBroadcastManager);
    }

    void teardown() {

        delete channelSystem;
        delete channelSettingsManager;
        delete channelBroadcastManager;
        delete pendingIOManager;
        delete channelMembershipManager;
        delete channelRegistry;
        delete clientRegistry;

        channelSystem = NULL;
        channelSettingsManager = NULL;
        channelBroadcastManager = NULL;
        pendingIOManager = NULL;
        channelMembershipManager = NULL;
        channelRegistry = NULL;
        clientRegistry = NULL;
    }
};

// CreateChannel

TEST(ChannelSystem, CreatesNewChannel) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_EQUAL("#channel", channelRegistry->findChannel("#channel").getName());
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, ThrowsWhenChannelAlreadyExists) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_THROWS(ChannelRegistry::ChannelAlreadyExistsException,
                     channelSystem->createChannel(1, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, ThrowsWhenClientNotFound) {
    try {
        CHECK_THROWS(ClientRegistry::ClientNotFoundException,
                     channelSystem->createChannel(1, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, ThrowsWhenInvalidChannelName) {
    try {
        clientRegistry->addClient(1);
        CHECK_THROWS(ChannelRegistry::InvalidChannelNameException,
                     channelSystem->createChannel(1, "channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, CreatorIsOperator) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_TRUE(channelRegistry->findChannel("#channel").isOperator(1));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// RemoveClientFromChannel

TEST(ChannelSystem, RemovesMemberClientFromChannel) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->removeClientFromChannel(2, "#channel");
        CHECK_FALSE(channelRegistry->findChannel("#channel").isMember(2));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, RemovesOperatorClientFromChannel) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->removeClientFromChannel(1, "#channel");
        CHECK_FALSE(channelRegistry->findChannel("#channel").isMember(1));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// AddInviteToChannel

TEST(ChannelSystem, AddsInviteToChannel) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addInviteToChannel(2, "#channel");
        CHECK_TRUE(channelRegistry->findChannel("#channel").isInvited(2));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// AddMemberToChannel

TEST(ChannelSystem, AddsMemberToChannel) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        CHECK_TRUE(channelRegistry->findChannel("#channel").isMember(2));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, ThrowsWhenAlreadyMember) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        CHECK_THROWS(ChannelMembershipManager::AlreadyMemberException,
                     channelSystem->addMemberToChannel(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// ConsumeInviteToChannel

TEST(ChannelSystem, ConsumensInviteToChannel) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addInviteToChannel(2, "#channel");
        channelSystem->consumeInviteToChannel(2, "#channel");
        CHECK_FALSE(channelRegistry->findChannel("#channel").isInvited(2));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// SetOperator

TEST(ChannelSystem, SetsOperator) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->setOperator(2, "#channel", true);
        CHECK_TRUE(channelRegistry->findChannel("#channel").isOperator(2));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, SetsNotOperator) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->setOperator(2, "#channel", true);
        channelSystem->setOperator(2, "#channel", false);
        CHECK_FALSE(channelRegistry->findChannel("#channel").isOperator(2));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, ThrowsWhenSetOperatorOnNonMember) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        CHECK_THROWS(ChannelMembershipManager::NotMemberException,
                     channelSystem->setOperator(2, "#channel", true));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// SetInviteOnly

TEST(ChannelSystem, InviteOnlyFalseByDefault) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_FALSE(channelRegistry->findChannel("#channel").isInviteOnly())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, SetsInviteOnlyTrue) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        channelSystem->setInviteOnly("#channel", true);
        CHECK_TRUE(channelRegistry->findChannel("#channel").isInviteOnly())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, SetsInviteOnlyFalse) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        channelSystem->setInviteOnly("#channel", true);
        channelSystem->setInviteOnly("#channel", false);
        CHECK_FALSE(channelRegistry->findChannel("#channel").isInviteOnly())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// SetTopicProtected

TEST(ChannelSystem, TopicProtectedFalseByDefault) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_FALSE(channelRegistry->findChannel("#channel").isTopicProtected())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, SetsTopicProtectedTrue) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        channelSystem->setTopicProtected("#channel", true);
        CHECK_TRUE(channelRegistry->findChannel("#channel").isTopicProtected())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, SetsTopicProtectedFalse) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        channelSystem->setTopicProtected("#channel", true);
        channelSystem->setTopicProtected("#channel", false);
        CHECK_FALSE(channelRegistry->findChannel("#channel").isTopicProtected())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// SetLimit

TEST(ChannelSystem, NoLimitByDefault) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_EQUAL(0, channelRegistry->findChannel("#channel").getLimit())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, SetsLimit) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        channelSystem->setLimit("#channel", 10);
        CHECK_EQUAL(10, channelRegistry->findChannel("#channel").getLimit())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// SetKey

TEST(ChannelSystem, NoKeyByDefault) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_EQUAL("", channelRegistry->findChannel("#channel").getKey())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, SetsKey) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        channelSystem->setKey("#channel", "key");
        CHECK_EQUAL("key", channelRegistry->findChannel("#channel").getKey())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// SetTopic

TEST(ChannelSystem, SetsTopic) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        channelSystem->setTopic("#channel", "topic");
        CHECK_EQUAL("topic", channelRegistry->findChannel("#channel").getTopic())
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// GetChannelDetails
#include <sstream>

SimpleString StringFrom(const ChannelSystem::ChannelDetails& d) {
    std::ostringstream oss;
    oss << "{name=" << d.name << ", topic=" << d.topic << ", key=" << d.key << ", limit=" << d.limit
        << ", inviteOnly=" << d.inviteOnly << ", topicProtected=" << d.topicProtected
        << ", members=[";

    for (std::set<int>::const_iterator it = d.members.begin(); it != d.members.end(); ++it) {
        if (it != d.members.begin())
            oss << ", ";
        oss << *it;
    }

    oss << "], operators=[";

    for (std::set<int>::const_iterator it = d.operators.begin(); it != d.operators.end(); ++it) {
        if (it != d.operators.begin())
            oss << ", ";
        oss << *it;
    }

    oss << "]}";
    return SimpleString(oss.str().c_str());
}

TEST(ChannelSystem, ChannelDetailsReturnCorrectData) {
    std::string channelName = "#test";
    std::string topic = "Test topic";
    std::string key = "secret";
    int limit = 10;
    bool inviteOnly = true;
    bool topicProtected = true;

    clientRegistry->addClient(5);
    clientRegistry->addClient(6);

    std::set<int> members;
    members.insert(5);
    members.insert(6);

    std::set<int> operators;
    operators.insert(5);

    channelSystem->createChannel(5, channelName);

    channelSystem->addMemberToChannel(6, channelName);

    channelSystem->setTopic(channelName, topic);
    channelSystem->setKey(channelName, key);
    channelSystem->setLimit(channelName, limit);
    channelSystem->setInviteOnly(channelName, inviteOnly);
    channelSystem->setTopicProtected(channelName, topicProtected);

    ChannelSystem::ChannelDetails expected(channelName, topic, key, limit, inviteOnly,
                                           topicProtected, members, operators);

    try {
        CHECK_EQUAL(expected, channelSystem->getChannelDetails(channelName));
    } catch (std::exception& e) {
        FAIL("Channel details were not retrieved correctly");
    }
}

// IsMember

TEST(ChannelSystem, CreatorIsMember) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_TRUE(channelSystem->isMember(1, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, AddedClientIsMember) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        CHECK_TRUE(channelSystem->isMember(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, NonMemberIsNotMember) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        CHECK_FALSE(channelSystem->isMember(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, RemovedClientIsNotMember) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->removeClientFromChannel(2, "#channel");
        CHECK_FALSE(channelSystem->isMember(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, IsMemberThrowsWhenChannelNotFound) {
    try {
        clientRegistry->addClient(1);
        CHECK_THROWS(ChannelRegistry::ChannelNotFoundException,
                     channelSystem->isMember(1, "#missing"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// IsOperator

TEST(ChannelSystem, CreatorIsOperatorQuery) {
    try {
        clientRegistry->addClient(1);
        channelSystem->createChannel(1, "#channel");
        CHECK_TRUE(channelSystem->isOperator(1, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, RegularMemberIsNotOperator) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        CHECK_FALSE(channelSystem->isOperator(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, PromotedMemberIsOperator) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->setOperator(2, "#channel", true);
        CHECK_TRUE(channelSystem->isOperator(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, DemotedOperatorIsNotOperator) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->setOperator(2, "#channel", true);
        channelSystem->setOperator(2, "#channel", false);
        CHECK_FALSE(channelSystem->isOperator(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, NonMemberIsNotOperator) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        CHECK_FALSE(channelSystem->isOperator(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// IsInvited

TEST(ChannelSystem, NotInvitedByDefault) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        CHECK_FALSE(channelSystem->isInvited(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, InvitedClientIsInvited) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addInviteToChannel(2, "#channel");
        CHECK_TRUE(channelSystem->isInvited(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, ConsumedInviteIsNotInvited) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addInviteToChannel(2, "#channel");
        channelSystem->consumeInviteToChannel(2, "#channel");
        CHECK_FALSE(channelSystem->isInvited(2, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, InviteDoesNotAffectOtherClients) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        clientRegistry->addClient(3);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addInviteToChannel(2, "#channel");
        CHECK_FALSE(channelSystem->isInvited(3, "#channel"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

// Broadcast

TEST(ChannelSystem, BroadcastDoesNotThrowForMember) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->broadcast(1, "#channel", "hello\r\n");
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, BroadcastThrowsWhenChannelNotFound) {
    try {
        clientRegistry->addClient(1);
        CHECK_THROWS(ChannelRegistry::ChannelNotFoundException,
                     channelSystem->broadcast(1, "#missing", "hello\r\n"));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}

TEST(ChannelSystem, BroadcastQueuesMessageForOtherMembers) {
    try {
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        channelSystem->createChannel(1, "#channel");
        channelSystem->addMemberToChannel(2, "#channel");
        channelSystem->broadcast(1, "#channel", "hello\r\n");
        CHECK_TRUE(!(pendingIOManager->getHasPendingOutput().empty()));
    } catch (std::exception& e) {
        FAIL(e.what());
    }
}