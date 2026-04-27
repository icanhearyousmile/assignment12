#include "Node.H"
#include "NodeImpl.H"
namespace dom
{
	Node::Node(const std::string& n, NodeType type, Document* document)
	{
		nodeImpl = std::make_unique<NodeImpl>(n, type, document, this);
	}

	Node::~Node()
	{
	}

	const std::string& Node::getNodeName(void)
	{
		return nodeImpl->getNodeName();
	}

	const std::string& Node::getNodeValue(void)
	{
		return nodeImpl->getNodeValue();
	}

	void Node::setNodeValue(const std::string& nodeValue)
	{
		nodeImpl->setNodeValue(nodeValue);
	}

	Node::NodeType Node::getNodeType(void)
	{
		return nodeImpl->getNodeType();
	}

	Node* Node::getParentNode(void)
	{
		return nodeImpl->getParentNode();
	}
	void Node::setNodeName(std::string nodeName)
	{
		nodeImpl->setNodeName(nodeName);
	}
	void Node::setParent(Node* parent)
	{
		nodeImpl->setParent(parent);
	}
	NodeList* Node::getChildNodes(void)
	{
		return nodeImpl->getChildNodes();
	}

	Node* Node::getFirstChild(void)
	{
		return nodeImpl->getFirstChild();
	}

	Node* Node::getLastChild(void)
	{
		return nodeImpl->getLastChild();
	}

	Node* Node::getPreviousSibling(void)
	{
		return nodeImpl->getPreviousSibling();
	}

	Node* Node::getNextSibling(void)
	{
		return nodeImpl->getNextSibling();
	}

	Document* Node::getOwnerDocument(void)
	{
		return nodeImpl->getOwnerDocument();
	}

	Node* Node::insertBefore(Node* newChild, Node* refChild)
	{
		return nodeImpl->insertBefore(newChild, refChild);
	}

	Node* Node::replaceChild(Node* newChild, Node* oldChild)
	{
		return nodeImpl->replaceChild(newChild, oldChild);
	}

	Node* Node::removeChild(Node* oldChild)
	{
		return nodeImpl->removeChild(oldChild);
	}

	Node* Node::appendChild(Node* newChild)
	{
		return nodeImpl->appendChild(newChild);
	}

	bool Node::hasChildNodes(void)
	{
		return nodeImpl->hasChildNodes();
	}

	const std::string& Node::getLocalName(void)
	{
		return nodeImpl->getLocalName();
	}
}
