#include "Element.H"
#include "ElementImpl.H"
#include "Attr.H"
#include "Document.H"
#include "VisitorInterface.H"
namespace dom
{
	Element::Element(Document* document) : Node("", Node::NodeType::ELEMENT_NODE, document)
	{
		impl = std::make_unique<ElementImpl>(document, this);
	}
	Element::Element(const std::string& tagName, Document* document) : Node(tagName, Node::NodeType::ELEMENT_NODE, document)
	{
		impl = std::make_unique<ElementImpl>(document, this);
	}

	Element::~Element()
	{
	}

	const std::string& Element::getAttribute(const std::string& name)
	{
		return impl->getAttribute(name);
	}

	Attr* Element::getAttributeNode(const std::string& name)
	{
		return impl->getAttributeNode(name);
	}

	NodeList* Element::getElementsByTagName(const std::string& tagName)
	{
		return impl->getElementsByTagName(tagName);
	}

	const std::string& Element::getTagName()
	{
		return impl->getTagName();
	}

	bool Element::hasAttribute(const std::string& name)
	{
		return impl->hasAttribute(name);
	}

	void Element::removeAttribute(const std::string& name)
	{
		impl->removeAttribute(name);
	}

	Attr* Element::removeAttributeNode(Attr* oldAttr)
	{
		return impl->removeAttributeNode(oldAttr);
	}

	void Element::setAttribute(const std::string& name, const std::string& value)
	{
		impl->setAttribute(name, value);
	}

	Attr* Element::setAttributeNode(Attr* newAttr)
	{
		return impl->setAttributeNode(newAttr);		
	}
	NamedNodeMap* Element::getAttributes()
	{
		return impl->getAttributes();
	}
	bool Element::hasAttributes()
	{
		return impl->hasAttributes();
	}
	void Element::Accept(VisitorInterface* visitor)
	{
		visitor->VisitElement(this);
	}
}