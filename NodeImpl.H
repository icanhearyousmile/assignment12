#pragma once

#include <string>
#include "NodeList.H"
#include "Node.H"

namespace dom
{
	class NodeImpl
	{
	private:
		Node* pimplOuter { nullptr };
		std::string	name;
		std::string	value;
		Node::NodeType nodeType{ Node::NodeType::NONE };
		Node* parent{ nullptr };
		NodeList	nodes;

		Node* getSibling(int direction);
		Document* document{ nullptr };
	public:
		NodeImpl(const std::string& name, Node::NodeType type, Document* outerDocument, Node* outer);
		virtual ~NodeImpl();

		virtual const std::string& getNodeName(void);
		virtual const std::string& getNodeValue(void);
		virtual void			setNodeValue(const std::string& nodeValue);
		virtual Node::NodeType		getNodeType(void);
		virtual void            setNodeName(std::string nodeName);
		virtual Node* getParentNode(void);
		virtual NodeList* getChildNodes(void);
		virtual Node* getFirstChild(void);
		virtual Node* getLastChild(void);
		virtual Node* getPreviousSibling(void);
		virtual Node* getNextSibling(void);
		virtual Document* getOwnerDocument(void);
		virtual Node* insertBefore(Node* newChild, Node* refChild);
		virtual Node* replaceChild(Node* newChild, Node* oldChild);
		virtual Node* removeChild(Node* oldChild);
		virtual Node* appendChild(Node* newChild);
		virtual bool			hasChildNodes(void);
		virtual const std::string& getLocalName(void);

		virtual void setParent(Node* parent);
	};
}
