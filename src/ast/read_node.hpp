#ifndef READ_NODE_HPP
#define READ_NODE_HPP

#include "statement_node.hpp"
#include "identifier_node.hpp"

#include <memory>

class ReadNode : public StatementNode {
public:
    explicit ReadNode(std::unique_ptr<IdentifierNode> identifier);

    const IdentifierNode& getIdentifier() const;

private:
    std::unique_ptr<IdentifierNode> identifier_;
};

#endif