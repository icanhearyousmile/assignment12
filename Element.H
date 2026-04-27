#pragma once

#include "Node.H"
#include "ComponentInterface.H"
#include "NamedNodeMap.H"
#include <string>

namespace dom
{
	class Attr;
	class NodeList;
	class Document;
	class ElementImpl;

	class Element : public virtual Node, public virtual ComponentInterface
	{
	private:
		std::unique_ptr<ElementImpl> impl;
	public:
		Element(dom::Document* document);
		Element(const std::string& tagName, dom::Document* document);
		virtual ~Element();

		virtual const std::string &	getAttribute(const std::string & name);
		virtual Attr *			getAttributeNode(const std::string & name);
		virtual NodeList *		getElementsByTagName(const std::string & tagName);
		virtual const std::string &	getTagName();
		virtual bool			hasAttribute(const std::string & name);
		virtual void			removeAttribute(const std::string & name);
		virtual Attr *			removeAttributeNode(Attr * oldAttr);
		virtual void			setAttribute(const std::string & name, const std::string & value);
		virtual Attr *			setAttributeNode(Attr * newAttr);

		virtual dom::NamedNodeMap *	getAttributes();
		virtual bool			hasAttributes();
		virtual void Accept(VisitorInterface* visitor) override;
	};
};
