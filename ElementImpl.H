#pragma once

#include <string>
#include "NamedNodeMap.H"

namespace dom
{
	class Document;
	class Attr;	
	class Node;
	class ElementImpl
	{
	private:
		NamedNodeMap_Impl attributes;
		Node* pimplOuter{ nullptr };		
	public:
		ElementImpl(Document* document, Node* outer);

		virtual ~ElementImpl();

		virtual const std::string& getAttribute(const std::string& name);
		virtual Attr* getAttributeNode(const std::string& name);
		virtual NodeList* getElementsByTagName(const std::string& tagName);
		virtual const std::string& getTagName();
		virtual bool hasAttribute(const std::string& name);
		virtual void removeAttribute(const std::string& name);
		virtual Attr* removeAttributeNode(Attr* oldAttr);
		virtual void setAttribute(const std::string& name, const std::string& value);
		virtual Attr* setAttributeNode(Attr* newAttr);

		virtual NamedNodeMap* getAttributes();
		virtual bool			hasAttributes();
	};
};


