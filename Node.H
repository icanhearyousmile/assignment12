#pragma once

#include <string>
#include <memory>
#include "NodeList.H"
#include "DOMException.H"

namespace dom
{
	class Document;
	class NodeImpl;
	class Node
	{
	private:
		std::unique_ptr<NodeImpl> nodeImpl;
	public:
		enum class NodeType {
			NONE,
			ATTRIBUTE_NODE,
			DOCUMENT_NODE,
			ELEMENT_NODE,
			TEXT_NODE,
			PROXY_ELEMENT
		};		
		Node(const std::string& name, NodeType type, Document* document);
		virtual ~Node();

		virtual const std::string &	getNodeName(void);
		virtual const std::string &	getNodeValue(void);
		virtual void			setNodeValue(const std::string & nodeValue);
		virtual void            setNodeName(std::string nodeName);
		virtual NodeType		getNodeType(void);
		virtual Node *			getParentNode(void);
		virtual NodeList *		getChildNodes(void);
		virtual Node *			getFirstChild(void);
		virtual Node *			getLastChild(void);
		virtual Node *			getPreviousSibling(void);
		virtual Node *			getNextSibling(void);
		virtual Document *		getOwnerDocument(void);
		virtual Node *			insertBefore(Node * newChild, Node * refChild);
		virtual Node *			replaceChild(Node * newChild, Node * oldChild);
		virtual Node *			removeChild(Node * oldChild);
		virtual Node *			appendChild(Node * newChild);
		virtual bool			hasChildNodes(void);
		virtual const std::string &	getLocalName(void);
		virtual void setParent(Node* parent);
	};	
};
