#include "Attr.H"
#include "VisitorInterface.H"
#include "AttrImpl.H"
namespace dom
{
	Attr::Attr(const std::string& tagName, Document* document) : Node(tagName, Node::NodeType::ATTRIBUTE_NODE, document)
	{
		impl = std::make_unique<AttrImpl>(this);
	}

	Attr::Attr(const std::string& tagName, const std::string& value, Document* document) : Node(tagName, Node::NodeType::ATTRIBUTE_NODE, document)
	{
		impl = std::make_unique<AttrImpl>(this);
		setValue(value);
	}

	Attr::~Attr()
	{
	}

	const std::string& Attr::getName(void)
	{
		return impl->getName();
	}

	const std::string& Attr::getValue(void)
	{
		return impl->getValue();
	}

	void Attr::setValue(const std::string& value)
	{
		impl->setValue(value);
	}

	dom::Element* Attr::getOwnerElement(void)
	{
		return impl->getOwnerElement();
	}

	void Attr::Accept(VisitorInterface* visitor)
	{
		visitor->VisitAttribute(this);
	}
}