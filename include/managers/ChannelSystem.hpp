#ifndef CHANNEL_SYSTEM_HPP
#define CHANNEL_SYSTEM_HPP

#include "../channel/ChannelRegistry.hpp"
#include "../exceptions_common/BaseException.hpp"
#include "./ChannelBroadcastManager.hpp"
#include "./ChannelMembershipManager.hpp"
#include "./ChannelSettingsManager.hpp"
#include <sstream>
#include <string>

/**
 * @brief Single entry point for everything related to channels.
 *
 * Facade over ChannelMembershipManager (membership, operators, invitations),
 * ChannelSettingsManager (modes, key, limit, topic), ChannelRegistry (channel lookup and name
 * validation) and ChannelBroadcastManager (message delivery). Commands talk only to this class.
 *
 * Besides delegating, it enforces the channel modes on joins: invite-only and user limit.
 * Permission checks ("is the caller an operator?") are the caller's responsibility.
 *
 * Channel names are validated by ChannelRegistry and are case-insensitive.
 * It owns none of the objects it works with. It is not copyable.
 */
class ChannelSystem {
  private:
    ChannelMembershipManager& membershipManager;
    ChannelSettingsManager& settingsManager;
    ChannelRegistry& channelRegistry;
    ChannelBroadcastManager& broadcastManager;

    ChannelSystem(const ChannelSystem&);
    ChannelSystem& operator=(const ChannelSystem&);

  public:
    struct ChannelDetails {
        std::string name;
        std::string topic;
        std::string key;
        int limit;
        bool inviteOnly;
        bool topicProtected;
        std::set<int> members;
        std::set<int> operators;

        ChannelDetails(const std::string& name, const std::string& topic,
                                     const std::string& key, int limit, bool inviteOnly,
                                     bool topicProtected, const std::set<int>& members,
                                     const std::set<int>& operators);
        bool operator==(const ChannelDetails& other) const;
        bool operator!=(const ChannelDetails& other) const;
    };

    /**
     * @brief Constructs a ChannelSystem.
     * @param membershipManager Manager of memberships, operators and invitations.
     * @param settingsManager Manager of channel settings.
     * @param channelRegistry Registry of existing channels.
     * @param broadcastManager Manager that delivers messages to channel members.
     */
    ChannelSystem(ChannelMembershipManager& membershipManager,
                  ChannelSettingsManager& settingsManager, ChannelRegistry& channelRegistry,
                  ChannelBroadcastManager& broadcastManager);
    ~ChannelSystem();

    // Membership

    /**
     * @brief Creates a channel; the client becomes its first member and operator.
     * @throws ClientRegistry::ClientNotFoundException if the client does not exist.
     * @throws ChannelRegistry::InvalidChannelNameException if the name is invalid.
     * @throws ChannelRegistry::ChannelAlreadyExistsException if the channel already exists.
     */
    void createChannel(int fd, const std::string& channelName);

    /**
     * @brief Adds a client to an existing channel as an ordinary member, consuming its
     * invitation if any.
     * @throws ClientRegistry::ClientNotFoundException if the client does not exist.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     * @throws ChannelMembershipManager::AlreadyMemberException if already a member.
     * @throws ChannelAccessDeniedException if the channel is invite-only and the client is not
     * invited, or its user limit has been reached.
     */
    void addMemberToChannel(int fd, const std::string& channelName);

    /**
     * @brief Removes a client from a channel. The channel is destroyed if it becomes empty.
     * @throws ClientRegistry::ClientNotFoundException if the client does not exist.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     * @throws ChannelMembershipManager::NotMemberException if the client is not a member.
     */
    void removeClientFromChannel(int fd, const std::string& channelName);

    /**
     * @brief Grants or revokes operator status of a member.
     * @throws ClientRegistry::ClientNotFoundException if the client does not exist.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     * @throws ChannelMembershipManager::NotMemberException if the client is not a member.
     */
    void setOperator(int fd, const std::string& channelName, bool isOperator);

    // Invitations

    /**
     * @brief Records an invitation for a client.
     * @throws ClientRegistry::ClientNotFoundException if the client does not exist.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     */
    void addInviteToChannel(int fd, const std::string& channelName);

    /**
     * @brief Consumes the invitation of a client. Without invitation it has no effect.
     * @throws ClientRegistry::ClientNotFoundException if the client does not exist.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     */
    void consumeInviteToChannel(int fd, const std::string& channelName);

    // Settings (none of them alters members, operators or invitations)

    /** @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist. */
    void setInviteOnly(const std::string& channelName, bool inviteOnly);

    /** @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist. */
    void setTopicProtected(const std::string& channelName, bool topicProtected);

    /**
     * @param limit 0 removes the limit.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     */
    void setLimit(const std::string& channelName, int limit);

    /**
     * @param key An empty key removes it.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     */
    void setKey(const std::string& channelName, const std::string& key);

    /**
     * @param topic An empty topic clears it.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     */
    void setTopic(const std::string& channelName, const std::string& topic);

    // Queries

    /**
     * @brief Builds a snapshot of a channel (name, topic, key, limit, modes, members and
     * operators). Used, for example, to reply to a JOIN with the topic and the member list.
     * @return A copy that is independent from the channel.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     */
    ChannelDetails getChannelDetails(const std::string& channelName) const;

    /**
     * @throws ClientRegistry::ClientNotFoundException if the client does not exist.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     */
    bool isMember(int fd, const std::string& channelName) const;

    /** @copydoc isMember */
    bool isOperator(int fd, const std::string& channelName) const;

    /** @copydoc isMember */
    bool isInvited(int fd, const std::string& channelName) const;

    // Messaging

    /**
     * @brief Delivers a message exactly once to every current member of the channel except the
     * sender. Non-members never receive it.
     * @param fd The sender.
     * @param channelName The target channel.
     * @param message The message to deliver.
     * @throws ClientRegistry::ClientNotFoundException if the sender does not exist.
     * @throws ChannelRegistry::ChannelNotFoundException if the channel does not exist.
     * @throws ChannelMembershipManager::NotMemberException if the sender is not a member.
     */
    void broadcast(int fd, const std::string& channelName, const std::string& message);
};

#endif // CHANNEL_SYSTEM_HPP