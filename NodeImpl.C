#include "NodeImpl.H"
namespace dom 
{
	NodeImpl::NodeImpl(const std::string& n, Node::NodeType type, Document* outerDocument, Node* outer) : name(n), nodeType(type), document(outerDocument), pimplOuter(outer)
	{
	}

	NodeImpl::~NodeImpl()
	{
	}

	const std::string& NodeImpl::getNodeName(void)
	{
		return name;
	}

	const std::string& NodeImpl::getNodeValue(void)
	{
		return value;
	}

	void NodeImpl::setNodeValue(const std::string& nodeValue)
	{
		value = nodeValue;
	}

	dom::Node::NodeType NodeImpl::getNodeType(void)
	{
		return nodeType;
	}

	dom::Node* NodeImpl::getParentNode(void)
	{
		return parent;
	}
	void NodeImpl::setNodeName(std::string nodeName)
	{
		name = nodeName;
	}

	dom::NodeList* NodeImpl::getChildNodes(void)
	{
		return &nodes;
	}

	dom::Node* NodeImpl::getFirstChild(void)
	{
		return *nodes.begin();
	}

	dom::Node* NodeImpl::getLastChild(void)
	{
		return *(--nodes.end());
	}

	dom::Node* NodeImpl::getPreviousSibling(void)
	{
		return getSibling(-1);
	}

	dom::Node* NodeImpl::getNextSibling(void)
	{
		return getSibling(1);
	}

	dom::Document* NodeImpl::getOwnerDocument(void)
	{
		return document;
	}

	dom::Node* NodeImpl::insertBefore(dom::Node* newChild, dom::Node* refChild)
	{
		if (newChild->getOwnerDocument() != getOwnerDocument())
			throw dom::DOMException(dom::DOMExceptionType::WRONG_DOCUMENT_ERR, "New Child is not a part of this document.");

		if (newChild->getParentNode() != 0)
			newChild->getParentNode()->removeChild(newChild);

		if (refChild == 0)
		{
			nodes.push_back(newChild);
			newChild->setParent(pimplOuter);
			return newChild;
		}

		dom::NodeList::iterator	index = nodes.find(refChild);

		if (index == nodes.end())
			throw dom::DOMException(dom::DOMExceptionType::NOT_FOUND_ERR, "Reference Child is not a child of this node.");

		nodes.insert(++index, newChild);
		newChild->setParent(pimplOuter);

		return newChild;
	}

	dom::Node* NodeImpl::replaceChild(dom::Node* newChild, dom::Node* oldChild)
	{
		if (newChild->getOwnerDocument() != getOwnerDocument())
			throw dom::DOMException(dom::DOMExceptionType::WRONG_DOCUMENT_ERR, "New Child is not a part of this document.");

		if (newChild->getParentNode() != 0)
			newChild->getParentNode()->removeChild(newChild);

		dom::NodeList::iterator	index = nodes.find(oldChild);

		if (index == nodes.end())
			throw dom::DOMException(dom::DOMExceptionType::NOT_FOUND_ERR, "Old Child is not a child of this node.");

		nodes.insert(index, newChild);
		newChild->setParent(pimplOuter);
		(*index)->setParent(0);
		nodes.erase(index);

		return oldChild;
	}

	dom::Node* NodeImpl::removeChild(dom::Node* oldChild)
	{
		dom::NodeList::iterator	index = nodes.find(oldChild);

		if (index == nodes.end())
			throw dom::DOMException(dom::DOMExceptionType::NOT_FOUND_ERR, "Old Child is not a child of this node.");

		(*index)->setParent(0);
		nodes.erase(index);

		return oldChild;
	}

	dom::Node* NodeImpl::appendChild(dom::Node* newChild)
	{
		if (newChild->getOwnerDocument() != getOwnerDocument())
			throw dom::DOMException(dom::DOMExceptionType::WRONG_DOCUMENT_ERR, "New Child is not a part of this document.");

		if (newChild->getParentNode() != 0)
			newChild->getParentNode()->removeChild(newChild);

		nodes.push_back(newChild);
		newChild->setParent(pimplOuter);

		return newChild;
	}

	bool			NodeImpl::hasChildNodes(void)
	{
		return nodes.size() > 0;
	}

	const std::string& NodeImpl::getLocalName(void)
	{
		return name;
	}

	void NodeImpl::setParent(dom::Node* parent)
	{
		this->parent = parent;
	}

	dom::Node* NodeImpl::getSibling(int direction)
	{
		if (parent == 0)
			return 0;

		dom::NodeList::iterator	i = parent->getChildNodes()->find(pimplOuter);

		if (direction < 0)
		{
			if (i == parent->getChildNodes()->begin())
				return 0;
			else
				return *(--i);
		}
		else
		{
			i++;

			if (i == parent->getChildNodes()->end())
				return 0;
			else
				return *i;
		}
	}
}