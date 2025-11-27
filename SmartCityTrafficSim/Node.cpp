// File: Node.cpp
#include "Node.h"

Node::Node(int id, const QPointF& position, NodeType type)
    : id(id), position(position), type(type), hasLight(false), density(0.0) {
    name = QString("Node_%1").arg(id);
}
