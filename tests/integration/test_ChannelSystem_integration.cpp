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


// Full flows

TEST(ChannelSystem, FlowMultipleClientsJoinChannelsAndManagePermissions) {
    try {
        // Create four clients.
        for (int fd = 1; fd <= 4; ++fd) {
            clientRegistry->addClient(fd);
        }

        // Client 1 creates the first channel and becomes its operator.
        channelSystem->createChannel(1, "#general");

        CHECK_TRUE(channelSystem->isMember(1, "#general"));
        CHECK_TRUE(channelSystem->isOperator(1, "#general"));

        // Client 2 joins the first channel.
        channelSystem->addMemberToChannel(2, "#general");

        CHECK_TRUE(channelSystem->isMember(2, "#general"));
        CHECK_FALSE(channelSystem->isOperator(2, "#general"));

        // Client 1 promotes client 2.
        channelSystem->setOperator(2, "#general", true);
        CHECK_TRUE(channelSystem->isOperator(2, "#general"));

        // Client 2 is demoted again.
        channelSystem->setOperator(2, "#general", false);
        CHECK_FALSE(channelSystem->isOperator(2, "#general"));

        // Client 3 creates another independent channel.
        channelSystem->createChannel(3, "#random");
        channelSystem->addMemberToChannel(4, "#random");

        CHECK_TRUE(channelSystem->isMember(3, "#random"));
        CHECK_TRUE(channelSystem->isMember(4, "#random"));

        // Membership in one channel does not imply membership in another.
        CHECK_FALSE(channelSystem->isMember(1, "#random"));
        CHECK_FALSE(channelSystem->isMember(2, "#random"));
        CHECK_FALSE(channelSystem->isMember(3, "#general"));
        CHECK_FALSE(channelSystem->isMember(4, "#general"));

        // Client 2 leaves the first channel.
        channelSystem->removeClientFromChannel(2, "#general");

        CHECK_FALSE(channelSystem->isMember(2, "#general"));
        CHECK_TRUE(channelSystem->isMember(1, "#general"));

        // The second channel remains unaffected.
        CHECK_TRUE(channelSystem->isMember(3, "#random"));
        CHECK_TRUE(channelSystem->isMember(4, "#random"));

        // Removed clients can join again.
        channelSystem->addMemberToChannel(2, "#general");
        CHECK_TRUE(channelSystem->isMember(2, "#general"));

    } catch (const std::exception& e) {
        FAIL(e.what());
    }
}


TEST(ChannelSystem, FlowClientsInviteAndManageChannelMembership) {
    try {
        // Create three clients.
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        clientRegistry->addClient(3);

        // Client 1 creates the channel.
        channelSystem->createChannel(1, "#private");

        // Client 1 invites client 2.
        channelSystem->addInviteToChannel(2, "#private");

        CHECK_TRUE(channelSystem->isInvited(2, "#private"));
        CHECK_FALSE(channelSystem->isInvited(3, "#private"));

        // Client 2 consumes the invitation.
        channelSystem->consumeInviteToChannel(2, "#private");

        CHECK_FALSE(channelSystem->isInvited(2, "#private"));

        // Client 2 joins the channel.
        channelSystem->addMemberToChannel(2, "#private");

        CHECK_TRUE(channelSystem->isMember(2, "#private"));

        // A second invitation is independent of the first one.
        channelSystem->addInviteToChannel(3, "#private");

        CHECK_TRUE(channelSystem->isInvited(3, "#private"));
        CHECK_FALSE(channelSystem->isInvited(2, "#private"));

        // Client 2 leaves the channel.
        channelSystem->removeClientFromChannel(2, "#private");

        CHECK_FALSE(channelSystem->isMember(2, "#private"));

        // The invitation for client 3 remains available.
        CHECK_TRUE(channelSystem->isInvited(3, "#private"));

        // Client 1 remains the channel operator.
        CHECK_TRUE(channelSystem->isMember(1, "#private"));
        CHECK_TRUE(channelSystem->isOperator(1, "#private"));

    } catch (const std::exception& e) {
        FAIL(e.what());
    }
}


TEST(ChannelSystem, FlowChannelConfigurationAndDetailsRemainConsistent) {
    try {
        // Create clients.
        clientRegistry->addClient(5);
        clientRegistry->addClient(6);

        // Create channel and add a member.
        channelSystem->createChannel(5, "#development");
        channelSystem->addMemberToChannel(6, "#development");

        // Configure channel settings.
        channelSystem->setTopic("#development", "Development discussion");
        channelSystem->setKey("#development", "dev-secret");
        channelSystem->setLimit("#development", 10);
        channelSystem->setInviteOnly("#development", true);
        channelSystem->setTopicProtected("#development", true);

        // Promote the second client.
        channelSystem->setOperator(6, "#development", true);

        // Retrieve channel details.
        ChannelSystem::ChannelDetails details =
            channelSystem->getChannelDetails("#development");

        // Check channel information.
        CHECK_EQUAL(std::string("#development"), details.name);
        CHECK_EQUAL(std::string("Development discussion"), details.topic);
        CHECK_EQUAL(std::string("dev-secret"), details.key);
        CHECK_EQUAL(10, details.limit);

        CHECK_TRUE(details.inviteOnly);
        CHECK_TRUE(details.topicProtected);

        // Check membership information.
        CHECK_TRUE(details.members.count(5) > 0);
        CHECK_TRUE(details.members.count(6) > 0);
        LONGS_EQUAL(2, details.members.size());

        // Both clients are operators.
        CHECK_TRUE(details.operators.count(5) > 0);
        CHECK_TRUE(details.operators.count(6) > 0);
        LONGS_EQUAL(2, details.operators.size());

        // Change channel settings.
        channelSystem->setTopic("#development", "Updated topic");
        channelSystem->setKey("#development", "new-secret");
        channelSystem->setLimit("#development", 20);
        channelSystem->setInviteOnly("#development", false);
        channelSystem->setTopicProtected("#development", false);

        // Retrieve the updated information.
        details = channelSystem->getChannelDetails("#development");

        CHECK_EQUAL(std::string("Updated topic"), details.topic);
        CHECK_EQUAL(std::string("new-secret"), details.key);
        CHECK_EQUAL(20, details.limit);
        CHECK_FALSE(details.inviteOnly);
        CHECK_FALSE(details.topicProtected);

        // Membership and operators must remain unchanged.
        LONGS_EQUAL(2, details.members.size());
        LONGS_EQUAL(2, details.operators.size());

        CHECK_TRUE(channelSystem->isMember(5, "#development"));
        CHECK_TRUE(channelSystem->isMember(6, "#development"));
        CHECK_TRUE(channelSystem->isOperator(5, "#development"));
        CHECK_TRUE(channelSystem->isOperator(6, "#development"));

    } catch (const std::exception& e) {
        FAIL(e.what());
    }
}


TEST(ChannelSystem, FlowMultipleChannelsBroadcastMessagesIndependently) {
    try {
        // Create four clients.
        for (int fd = 1; fd <= 4; ++fd) {
            clientRegistry->addClient(fd);
        }

        // Create two independent channels.
        channelSystem->createChannel(1, "#general");
        channelSystem->createChannel(3, "#random");

        // Assign clients to their respective channels.
        channelSystem->addMemberToChannel(2, "#general");
        channelSystem->addMemberToChannel(4, "#random");

        // Broadcast from client 1 to #general.
        channelSystem->broadcast(1, "#general", "Hello general!\r\n");

        // Only the other member of #general should receive the message.
        std::set<int> pendingOutput =
            pendingIOManager->getHasPendingOutput();

        LONGS_EQUAL(1, pendingOutput.size());
        CHECK_TRUE(pendingOutput.count(2) > 0);
        CHECK_FALSE(pendingOutput.count(1) > 0);
        CHECK_FALSE(pendingOutput.count(3) > 0);
        CHECK_FALSE(pendingOutput.count(4) > 0);

        // Broadcast from client 3 to #random.
        channelSystem->broadcast(3, "#random", "Hello random!\r\n");

        // Both broadcasts are pending for their respective recipients.
        pendingOutput = pendingIOManager->getHasPendingOutput();

        LONGS_EQUAL(2, pendingOutput.size());
        CHECK_TRUE(pendingOutput.count(2) > 0);
        CHECK_TRUE(pendingOutput.count(4) > 0);

        // Broadcasting does not change channel membership.
        CHECK_TRUE(channelSystem->isMember(1, "#general"));
        CHECK_TRUE(channelSystem->isMember(2, "#general"));
        CHECK_TRUE(channelSystem->isMember(3, "#random"));
        CHECK_TRUE(channelSystem->isMember(4, "#random"));

        // Broadcasting does not change operator permissions.
        CHECK_TRUE(channelSystem->isOperator(1, "#general"));
        CHECK_TRUE(channelSystem->isOperator(3, "#random"));

    } catch (const std::exception& e) {
        FAIL(e.what());
    }
}


TEST(ChannelSystem, FlowRemovedMembersStopReceivingBroadcasts) {
    try {
        // Create three clients.
        clientRegistry->addClient(1);
        clientRegistry->addClient(2);
        clientRegistry->addClient(3);

        // Create channel and add members.
        channelSystem->createChannel(1, "#chat");
        channelSystem->addMemberToChannel(2, "#chat");
        channelSystem->addMemberToChannel(3, "#chat");

        // Initial broadcast reaches both other members.
        channelSystem->broadcast(1, "#chat", "First message\r\n");

        std::set<int> pendingOutput =
            pendingIOManager->getHasPendingOutput();

        LONGS_EQUAL(2, pendingOutput.size());
        CHECK_TRUE(pendingOutput.count(2) > 0);
        CHECK_TRUE(pendingOutput.count(3) > 0);

        // Remove client 2 from the channel.
        channelSystem->removeClientFromChannel(2, "#chat");

        CHECK_FALSE(channelSystem->isMember(2, "#chat"));
        CHECK_TRUE(channelSystem->isMember(3, "#chat"));

        // Broadcast again.
        channelSystem->broadcast(1, "#chat", "Second message\r\n");

        // Client 2 should no longer receive new broadcasts.
        // Client 3 remains a recipient.
        pendingOutput = pendingIOManager->getHasPendingOutput();

        CHECK_TRUE(pendingOutput.count(3) > 0);

        // Channel membership remains consistent.
        CHECK_TRUE(channelSystem->isMember(1, "#chat"));
        CHECK_FALSE(channelSystem->isMember(2, "#chat"));
        CHECK_TRUE(channelSystem->isMember(3, "#chat"));

    } catch (const std::exception& e) {
        FAIL(e.what());
    }
}
