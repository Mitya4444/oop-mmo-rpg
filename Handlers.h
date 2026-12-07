#pragma once

#include "Handler.h"

class CreateHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class MoveHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class AttackHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class CollectHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class HealHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class BuildHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class ResearchHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class DistributeHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class ProduceHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class StatsHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class InteractHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class EndTurnHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class HelpHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};

class LoggingHandler : public Handler {
public:
    using Handler::Handler;
    CommandResult handle(const std::string& cmd) override;
};
