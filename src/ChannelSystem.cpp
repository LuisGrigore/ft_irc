#include "../include/managers/ChannelSystem.hpp"

ChannelSystem::ChannelDetails::ChannelDetails(const std::string& name, const std::string& topic,
                                              const std::string& key, int limit, bool inviteOnly,
                                              bool topicProtected, const std::set<int>& members,
                                              const std::set<int>& operators)
    : name(name), topic(topic), key(key), limit(limit), inviteOnly(inviteOnly),
      topicProtected(topicProtected), members(members), operators(operators) {}

bool ChannelSystem::ChannelDetails::operator==(const ChannelDetails& other) const {
    return name == other.name && topic == other.topic && key == other.key && limit == other.limit &&
           inviteOnly == other.inviteOnly && topicProtected == other.topicProtected &&
           members == other.members && operators == other.operators;
}

bool ChannelSystem::ChannelDetails::operator!=(const ChannelDetails& other) const {
    return !(*this == other);
}

ChannelSystem::ChannelSystem(ChannelMembershipManager& membershipManager,
                             ChannelSettingsManager& settingsManager,
                             ChannelRegistry& channelRegistry,
                             ChannelBroadcastManager& broadcastManager)
    : membershipManager(membershipManager), settingsManager(settingsManager),
      channelRegistry(channelRegistry), broadcastManager(broadcastManager) {}

ChannelSystem::~ChannelSystem() {}

void ChannelSystem::createChannel(int fd, const std::string& channelName) {
    channelRegistry.addChannel(channelName);
    membershipManager.addMemberToChannel(fd, channelName);
    membershipManager.setOperator(fd, channelName, true);
}

void ChannelSystem::removeClientFromChannel(int fd, const std::string& channelName) {
    membershipManager.removeClientFromChannel(fd, channelName);
    if (channelRegistry.findChannel(channelName).getMembers().empty())
        channelRegistry.removeChannel(channelName);
}

void ChannelSystem::addInviteToChannel(int fd, const std::string& channelName) {
    membershipManager.addInviteToChannel(fd, channelName);
}

void ChannelSystem::addMemberToChannel(int fd, const std::string& channelName) {
    membershipManager.addMemberToChannel(fd, channelName);
}

void ChannelSystem::consumeInviteToChannel(int fd, const std::string& channelName) {
    membershipManager.consumeInviteToChannel(fd, channelName);
}

void ChannelSystem::setOperator(int fd, const std::string& channelName, bool isOperator) {
    membershipManager.setOperator(fd, channelName, isOperator);
}

void ChannelSystem::setInviteOnly(const std::string& channelName, bool inviteOnly) {
    settingsManager.setInviteOnly(channelName, inviteOnly);
}

void ChannelSystem::setTopicProtected(const std::string& channelName, bool topicProtected) {
    settingsManager.setTopicProtected(channelName, topicProtected);
}

void ChannelSystem::setLimit(const std::string& channelName, int limit) {
    settingsManager.setLimit(channelName, limit);
}

void ChannelSystem::setKey(const std::string& channelName, const std::string& key) {
    settingsManager.setKey(channelName, key);
}

void ChannelSystem::setTopic(const std::string& channelName, const std::string& topic) {
    settingsManager.setTopic(channelName, topic);
}

ChannelSystem::ChannelDetails
ChannelSystem::getChannelDetails(const std::string& channelName) const {
    Channel& channel = channelRegistry.findChannel(channelName);
    const std::set<int>& members = channel.getMembers();

    std::set<int> operators;
    for (std::set<int>::const_iterator it = members.begin(); it != members.end(); ++it)
        if (channel.isOperator(*it))
            operators.insert(*it);

    return ChannelDetails(channel.getName(), channel.getTopic(), channel.getKey(),
                          channel.getLimit(), channel.isInviteOnly(), channel.isTopicProtected(),
                          members, operators);
}

bool ChannelSystem::isMember(int fd, const std::string& channelName) const {
    return membershipManager.isMember(fd, channelName);
}

bool ChannelSystem::isOperator(int fd, const std::string& channelName) const {
    return membershipManager.isOperator(fd, channelName);
}

bool ChannelSystem::isInvited(int fd, const std::string& channelName) const {
    return membershipManager.isInvited(fd, channelName);
}

void ChannelSystem::broadcast(int fd, const std::string& channelName, const std::string& message) {
    broadcastManager.broadcast(fd, channelName, message);
}
