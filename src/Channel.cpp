#include "../incl/Channel.hpp"

Channel::Channel(const std::string& name): _name(name)
{
	_key.clear();
	_topic.clear();
}

Channel::~Channel() { }